// ==WindhawkMod==
// @id              explorer-tweaks
// @name            Explorer Tweaks
// @description     Windows 11 File Explorer için küçük görsel düzeltmeler: ince çizgiler, yumuşak seçim, toolbar'sız pencere, pin ikonsuz sol menü
// @version         2.0.0
// @author          omer
// @license         GPL-3.0
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -lole32 -loleaut32 -lruntimeobject -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Tweaks

Windows 11 File Explorer'a küçük görsel düzeltmeler yapan, tek başına çalışan
bir mod. Başka modlara bağlı değildir.

## Özellikler

- **Toolbar'ı (command bar) gizler.** Yeri boş kalmaz, dosya listesi yukarı
  kayar (`hideCommandBar`). Mod etkinleştirilmeden önce açılmış pencerelerde
  toolbar, pencere yeniden açılınca gizlenir.
- **Pin ikonlarını kaldırır.** Quick Access'teki pinli öğelerin yanındaki
  pin simgesi görünmez. Ayar kapatılınca ikonlar açık pencerelerde de hemen
  geri gelir (`hidePins`).
- **Sol menü ayraçlarını sadeleştirir.** Yatay ayraçlar sağdaki dikey ayraçla
  aynı renkte (#F7F7F7) çizilir (`subtleDividers`).
- **Sol menü seçimini yumuşatır.** Seçili/üzerine gelinen öğenin arka planı
  daha soluk, kenarlıksız, yuvarlak köşeli ve kenarlardan içeride çizilir
  (`softSelection`).
- **Sütun başlığının altına çizgi ekler.** Ayrıntılar görünümünde sütun
  başlıklarının altına, aralarındaki dikey çizgilerle aynı tipte (1 piksel,
  #E5E5E5) bir çizgi çizilir (`headerUnderline`). Mod etkinleştirilmeden önce
  açılmış pencerelerde görünmesi için pencereyi yeniden açmak gerekebilir.
- **Dosya listesi ve status bar çizgileri.** Status bar'ın üstüne tam
  genişlikte, dosya listesinin sağına son sütun hizasında aynı tipte ince
  çizgiler çizilir (`contentBox`).

Toolbar ve pin ikonları dışındaki özellikler yalnızca açık temada etkilidir; koyu temada
Windows'un kendi çizimi kalır.

## 2.0'da kaldırılanlar

Tab gizleme ile sol menüyü sıralama, yeniden adlandırma ve öğe gizleme
kaldırıldı. Toolbar artık XAML Diagnostics olmadan gizlenir: o yöntem kapanan
pencerelerin belleğini Explorer kapanana kadar tutuyordu. Kaldırılan özellikler
gerekiyorsa 1.0.0 sürümü git geçmişindedir.

## Kapsam dışı

Aç/Kaydet gibi başka uygulamaların pencereleri ve Windows 10.

Lisans: GPL-3.0.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hideCommandBar: true
  $name: Toolbar'ı gizle
- hidePins: true
  $name: Quick Access pin ikonlarını kaldır
- subtleDividers: true
  $name: Sol menü ayraçlarını sadeleştir
  $description: Yatay ayraçları sağdaki dikey ayraçla aynı renkte (açık temada) çizer.
- softSelection: true
  $name: Sol menü seçimini yumuşat
  $description: Açık temada sol menüdeki seçili/üzerine gelinen öğe arka planını daha soluk, kenarlıksız ve kenarlardan içeride çizer.
- headerUnderline: true
  $name: Sütun başlığının altına çizgi ekle
  $description: Açık temada Ayrıntılar görünümündeki sütun başlıklarının altına, aralarındaki dikey çizgilerle aynı tipte ince bir çizgi çizer.
- contentBox: true
  $name: Dosya listesi ve status bar çizgileri
  $description: Açık temada status bar'ın üstüne tam genişlikte ve dosya listesinin sağına (son sütun hizasında) başlık çizgileriyle aynı tipte ince çizgiler çizer.
*/
// ==/WindhawkModSettings==

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <algorithm>
#include <cwchar>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

// ===== Logic =====
// Windhawk'tan bağımsız saf mantık. ET_LOGIC_ONLY tanımlıyken tek başına
// derlenir (tests/logic_test.cpp), bu yüzden Windhawk başlığı gerektirmez.

// Son denemeden (last) bu yana interval dolduysa 0, dolmadıysa kalan süre.
// Saat geride görünürse (now < last) tam interval beklenir.
inline unsigned long long RetryDelay(unsigned long long now,
                                     unsigned long long last,
                                     unsigned long long interval) {
    if (now < last) {
        return interval;
    }
    unsigned long long elapsed = now - last;
    return elapsed >= interval ? 0 : interval - elapsed;
}

// ----- Toolbar -----

// Pencerenin üstündeki DWM cam bölgesinin yüksekliği: island'ın alt kenarı
// (istemci koord.). Island henüz boşsa ya da istemci alanının yarısından
// fazlasını kaplıyorsa (ön yüklenmiş, gösterilmemiş pencere) nullopt.
inline std::optional<int> GlassTop(const RECT& island, int clientHeight) {
    if (island.bottom <= island.top || island.bottom <= 0 ||
        island.bottom > clientHeight / 2) {
        return std::nullopt;
    }
    return island.bottom;
}

// ----- Sol menü ayraçları -----

// Yatay ayraçların rengi: ayar açık ve tema açıksa sağdaki dikey ayraçla aynı
// renk (#F7F7F7), aksi halde Windows'un rengi kalır (nullopt).
inline std::optional<COLORREF> DividerColorOverride(bool enabled,
                                                    bool lightTheme) {
    if (!enabled || !lightTheme) {
        return std::nullopt;
    }
    return RGB(0xF7, 0xF7, 0xF7);
}

// ----- Sol menü seçim/hover vurgusu -----

// uxtheme TreeView parçası ve durumları (vsstyle.h: TVP_TREEITEM, TREIS_*).
// Mantık bölümü Windhawk/SDK başlıklarına bağlı olmasın diye burada tekrarlanır.
constexpr int kTvpTreeItem = 1;
constexpr int kTreisHot = 2;
constexpr int kTreisSelected = 3;
constexpr int kTreisSelectedNotFocus = 5;
constexpr int kTreisHotSelected = 6;

// Yumuşatılmış vurgunun dolgu rengi: ayar açık, tema açık ve parça/durum
// TVP_TREEITEM'in hover/seçili durumlarından biriyse renk, aksi halde nullopt
// (Windows'un kendi çizimi kalır).
inline std::optional<COLORREF> SoftSelectionColor(bool enabled,
                                                  bool lightTheme,
                                                  int partId,
                                                  int stateId) {
    if (!enabled || !lightTheme || partId != kTvpTreeItem) {
        return std::nullopt;
    }
    switch (stateId) {
        case kTreisHot:
            return RGB(0xEE, 0xF5, 0xFC);
        case kTreisSelected:
            return RGB(0xE1, 0xEE, 0xFB);
        case kTreisSelectedNotFocus:
            return RGB(0xED, 0xED, 0xED);
        case kTreisHotSelected:
            return RGB(0xD9, 0xE8, 0xF8);
        default:
            return std::nullopt;
    }
}

// 96 DPI'a göre verilen piksel değerinin dpi'ya ölçeklenmiş hali.
inline int SoftSelectionScale(int pixelsAt96, int dpi) {
    return MulDiv(pixelsAt96, dpi > 0 ? dpi : 96, 96);
}

// Vurgunun bölme kenarlarından yatay içeri girintisi.
inline int SoftSelectionInset(int dpi) {
    return SoftSelectionScale(6, dpi);
}

// Köşe yarıçapı.
inline int SoftSelectionRadius(int dpi) {
    return SoftSelectionScale(4, dpi);
}

// Çizilecek dikdörtgen: yatayda girintili, dikey değişmez. Çok dar
// dikdörtgen ters dönmez (genişlik 0'a iner).
inline RECT SoftSelectionRect(const RECT& rect, int dpi) {
    int inset = SoftSelectionInset(dpi);
    RECT result = rect;
    result.left += inset;
    result.right -= inset;
    if (result.right < result.left) {
        result.left = result.right = rect.left + (rect.right - rect.left) / 2;
    }
    return result;
}

// ----- Sütun başlığı alt çizgisi -----

// uxtheme Header parçası (vsstyle.h: HP_HEADERITEM).
constexpr int kHpHeaderItem = 1;

inline wchar_t AsciiLower(wchar_t c) {
    return (c >= L'A' && c <= L'Z') ? static_cast<wchar_t>(c - L'A' + L'a') : c;
}

inline bool EqualsIgnoreCaseAscii(std::wstring_view a, std::wstring_view b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (size_t i = 0; i < a.size(); i++) {
        if (AsciiLower(a[i]) != AsciiLower(b[i])) {
            return false;
        }
    }
    return true;
}

// OpenThemeData'ya verilen sınıf listesi (noktalı virgülle ayrılmış, büyük/
// küçük harf duyarsız) "Header" ya da "...::Header" olan bir öğe içeriyor mu?
inline bool IsHeaderThemeClass(std::wstring_view classList) {
    constexpr std::wstring_view kHeader = L"Header";
    constexpr std::wstring_view kSuffix = L"::Header";
    while (true) {
        size_t end = classList.find(L';');
        std::wstring_view token = classList.substr(0, end);
        if (EqualsIgnoreCaseAscii(token, kHeader)) {
            return true;
        }
        if (token.size() >= kSuffix.size() &&
            EqualsIgnoreCaseAscii(
                token.substr(token.size() - kSuffix.size()), kSuffix)) {
            return true;
        }
        if (end == std::wstring_view::npos) {
            return false;
        }
        classList.remove_prefix(end + 1);
    }
}

// Başlık öğesinin alt kenarındaki 1 piksellik çizgi (tüm genişlikte).
inline RECT HeaderUnderlineRect(const RECT& rect) {
    return {rect.left, rect.bottom - 1, rect.right, rect.bottom};
}

// ----- Dosya listesi ve status bar çizgileri -----

inline bool IsEmptyRectValue(const RECT& r) {
    return r.right <= r.left || r.bottom <= r.top;
}

inline bool RectsIntersect(const RECT& a, const RECT& b) {
    return !IsEmptyRectValue(a) && !IsEmptyRectValue(b) && a.left < b.right &&
           b.left < a.right && a.top < b.bottom && b.top < a.bottom;
}

// Status bar'ın üst kenarı (dış DirectUI penceresinin istemci koordinatları):
// görünür CtrlNotifySink çocuklarının (nav pane, DefView) en alttaki kenarı.
// Boş dikdörtgenler sayılmaz. Çocuklar pencerenin altına kadar iniyorsa
// (status bar kapalı) ya da hiç çocuk yoksa nullopt.
inline std::optional<int> StatusTopY(const std::vector<RECT>& childRects,
                                     int clientBottom) {
    std::optional<int> bottom;
    for (const RECT& r : childRects) {
        if (!IsEmptyRectValue(r) && (!bottom || r.bottom > *bottom)) {
            bottom = r.bottom;
        }
    }
    if (!bottom || *bottom <= 0 || *bottom >= clientBottom) {
        return std::nullopt;
    }
    return bottom;
}

// Status bar'ın üstündeki tam genişlikte 1 piksellik çizgi.
inline std::optional<RECT> StatusBorderRect(const std::vector<RECT>& childRects,
                                            int clientWidth,
                                            int clientHeight) {
    std::optional<int> y = StatusTopY(childRects, clientHeight);
    if (!y || clientWidth <= 0) {
        return std::nullopt;
    }
    return RECT{0, *y, clientWidth, *y + 1};
}

// Dosya listesinin sağ kenarı: son sütun başlığının sağ kenarındaki ayraçla
// aynı x'te (lastRight - 1), başlığın altından pencerenin altına kadar 1
// piksellik dikey çizgi. Pencerenin dışına düşerse nullopt.
inline std::optional<RECT> RightBorderRect(int lastRight,
                                           int headerBottom,
                                           int clientWidth,
                                           int clientHeight) {
    if (lastRight <= 0 || lastRight - 1 >= clientWidth) {
        return std::nullopt;
    }
    int top = std::max(headerBottom, 0);
    if (top >= clientHeight) {
        return std::nullopt;
    }
    return RECT{lastRight - 1, top, lastRight, clientHeight};
}

// Nav pane ile dosya listesi arasındaki dış DirectUI şeridinde, başlık alt
// çizgisinin devamı olan 1 piksellik yatay parça (dış DirectUI istemci koord.).
// navRight: nav pane CtrlNotifySink'inin sağ kenarı; fileList: dosya listesi
// penceresi (dış istemci koord.); headerBottom: dosya listesinin kendi istemci
// koordinatlarında başlığın alt kenarı. Arada boşluk yoksa ya da çizgi dosya
// listesinin dışına düşerse nullopt.
inline std::optional<RECT> HeaderGapRect(int navRight,
                                         const RECT& fileList,
                                         int headerBottom) {
    if (headerBottom <= 0 || IsEmptyRectValue(fileList) ||
        navRight >= fileList.left) {
        return std::nullopt;
    }
    int y = fileList.top + headerBottom - 1;
    if (y >= fileList.bottom) {
        return std::nullopt;
    }
    return RECT{navRight, y, fileList.left, y + 1};
}

// Status bar şeridindeki küçük bir tema çiziminin (görünüm düğmeleri:
// Ayrıntılar / Döşemeler seçim kutusu) küçültülmüş dikdörtgeni. dcRect:
// çağrının kendi (DC) koordinatlarındaki dikdörtgen; clientRect: aynı
// dikdörtgen dış DirectUI istemci koordinatlarında; statusTop: status bar'ın
// üst kenarı (istemci koord.). Şeritte (top >= statusTop - 1) ve en çok 40 DIP
// kare ise dcRect her kenardan 2 DIP içeri alınır; değilse nullopt.
inline std::optional<RECT> StatusButtonRect(const RECT& dcRect,
                                            const RECT& clientRect,
                                            int statusTop,
                                            int dpi) {
    if (dpi <= 0) {
        dpi = 96;
    }
    if (IsEmptyRectValue(dcRect) || IsEmptyRectValue(clientRect) ||
        clientRect.top < statusTop - 1) {
        return std::nullopt;
    }
    int maxSize = MulDiv(40, dpi, 96);
    if (clientRect.right - clientRect.left > maxSize ||
        clientRect.bottom - clientRect.top > maxSize) {
        return std::nullopt;
    }
    int inset = MulDiv(2, dpi, 96);
    RECT r{dcRect.left + inset, dcRect.top + inset, dcRect.right - inset,
           dcRect.bottom - inset};
    if (IsEmptyRectValue(r)) {
        return std::nullopt;
    }
    return r;
}

// Dosya listesindeki sütun başlığı şeridi (istemci koordinatları): öğelerin
// en üst/en alt kenarı ve son sütunun sağ kenarı.
struct HeaderGeometry {
    bool valid = false;
    int top = 0;
    int bottom = 0;
    int right = 0;
};

// Bir boyamada çizilen başlık öğesini (istemci koordinatları) birleştirir.
inline void AccumulateHeaderItem(HeaderGeometry& g, const RECT& item) {
    if (IsEmptyRectValue(item)) {
        return;
    }
    if (!g.valid) {
        g = {true, item.top, item.bottom, item.right};
        return;
    }
    g.top = std::min<int>(g.top, item.top);
    g.bottom = std::max<int>(g.bottom, item.bottom);
    g.right = std::max<int>(g.right, item.right);
}

// Bir boyamadan sonra saklanacak başlık geometrisi. stored: önceki değer;
// drawn: bu boyamada çizilen öğelerin birleşimi; update: boyamanın güncelleme
// dikdörtgeni (istemci koordinatları). DirectUI kısmi boyar (hover): yalnızca
// bazı sütunlar çizildiyse son sütunun kenarı korunur. Güncelleme eski son
// kenarı kapsadığı halde daha dar çizildiyse sütunlar daralmıştır. Başlık
// şeridine değen bir boyamada hiç öğe çizilmediyse başlık yoktur (ör. başka
// bir görünüme geçildi).
inline HeaderGeometry NextHeaderGeometry(const HeaderGeometry& stored,
                                         const HeaderGeometry& drawn,
                                         const RECT& update) {
    if (drawn.valid) {
        if (!stored.valid || drawn.right >= stored.right) {
            return drawn;
        }
        RECT edge{stored.right - 1, stored.top, stored.right, stored.bottom};
        return RectsIntersect(edge, update) ? drawn : stored;
    }
    if (stored.valid &&
        RectsIntersect(RECT{0, stored.top, stored.right, stored.bottom},
                       update)) {
        return {};
    }
    return stored;
}

// ===== End Logic =====

#ifndef ET_LOGIC_ONLY

#include <commctrl.h>
#include <dwmapi.h>
#include <unknwn.h>
#include <uxtheme.h>
#include <windhawk_utils.h>

// windows.h'deki GetCurrentTime makrosu C++/WinRT XAML başlıklarıyla çakışır.
#undef GetCurrentTime
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>

#include <atomic>
#include <functional>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <unordered_map>
#include <unordered_set>
#include <utility>

// Wh_ModBeforeUninit'te true olur. Bundan sonra kancalar hiçbir şey eklemez ve
// davranışı değiştirmez (doğrudan orijinale geçer).
std::atomic<bool> g_unloading{false};

// Bir ağaç kendi thread'inde ayrılamazsa DLL süreç ömrü boyunca yüklü tutulur:
// Windhawk modu kapatır ama kod bellekten kalkmaz, geride kalan subclass
// çökmeye yol açmaz. Mod yeniden açılırsa aynı görüntü yüklenir; bu yüzden
// süreç başına durum Wh_ModInit'te sıfırlanır.
std::atomic<bool> g_modulePinned{false};

void PinModule(const wchar_t* reason) {
    Wh_Log(L"%s; keeping the mod loaded for the life of the process", reason);
    if (g_modulePinned.exchange(true)) {
        return;
    }
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_PIN |
                                GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                            reinterpret_cast<LPCWSTR>(&PinModule), &module)) {
        Wh_Log(L"PinModule: GetModuleHandleExW failed (%u); unloading is "
               L"unsafe",
               GetLastError());
        g_modulePinned.store(false);
    }
}

// ===== Settings =====

struct Settings {
    bool hideCommandBar = true;
    bool hidePins = true;
    bool subtleDividers = true;
    bool softSelection = true;
    bool headerUnderline = true;
    bool contentBox = true;
};

// Ayarların değişmez anlık görüntüsü. Wh_ModSettingsChanged Explorer'ın UI
// thread'lerinden farklı bir thread'de çalışır; okuyucular GetConfig() ile
// kendi kopyalarını alır, yazıcı yeni bir Config kurup işaretçiyi değiştirir.
struct Config {
    Settings settings;
};

std::mutex g_configMutex;
std::shared_ptr<const Config> g_config = std::make_shared<const Config>();

std::shared_ptr<const Config> GetConfig() {
    std::lock_guard<std::mutex> lock(g_configMutex);
    return g_config;
}

void PublishConfig(const Settings& settings) {
    std::shared_ptr<const Config> config =
        std::make_shared<const Config>(Config{settings});
    {
        std::lock_guard<std::mutex> lock(g_configMutex);
        g_config.swap(config);
    }
    // Eski Config (son okuyucu bırakmadıysa) kilidin dışında serbest kalır.
}

Settings LoadSettings() {
    Settings s;
    s.hideCommandBar = Wh_GetIntSetting(L"hideCommandBar") != 0;
    s.hidePins = Wh_GetIntSetting(L"hidePins") != 0;
    s.subtleDividers = Wh_GetIntSetting(L"subtleDividers") != 0;
    s.softSelection = Wh_GetIntSetting(L"softSelection") != 0;
    s.headerUnderline = Wh_GetIntSetting(L"headerUnderline") != 0;
    s.contentBox = Wh_GetIntSetting(L"contentBox") != 0;
    return s;
}

// ===== Run on window thread =====

// Wh_ModInit'te kaydedilir (global dinamik başlatıcı yerine).
UINT g_runMsg = 0;

constexpr UINT kRunTimeoutMs = 2000;

enum RunState : int { kRunPending, kRunRunning, kRunDone, kRunAbandoned };

struct RunRequest {
    std::function<void()> fn;
    std::atomic<int> state{kRunPending};
};

// Hedef thread'de, g_runMsg pencere prosedürüne ulaşmadan önce çalışır.
LRESULT CALLBACK RunCallWndProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && g_runMsg) {
        const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp->message == g_runMsg && cwp->lParam) {
            auto* req = reinterpret_cast<RunRequest*>(cwp->lParam);
            // Aynı thread'de birden fazla hook kurulu olabilir (eşzamanlı iki
            // çağıran); her istek yalnızca bir kez çalışır.
            int expected = kRunPending;
            if (req->state.compare_exchange_strong(expected, kRunRunning)) {
                req->fn();
                req->state.store(kRunDone);
            }
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

// fn'i hwnd'nin thread'inde senkron olarak çalıştırır. Çağıran hiçbir kilit
// tutmamalıdır: fn hedef thread'de aynı kilitleri alabilir. fn çalıştıysa true;
// zaman aşımı ya da hata durumunda false (fn o zaman hiç çalışmaz).
bool RunOnWindowThread(HWND hwnd, std::function<void()> fn) {
    DWORD pid = 0;
    DWORD threadId = GetWindowThreadProcessId(hwnd, &pid);
    if (!threadId) {
        Wh_Log(L"RunOnWindowThread: invalid window %p", hwnd);
        return false;
    }
    // Tutamaç yok edilip başka bir süreçte yeniden kullanılmış olabilir; hook
    // o sürece kurulmamalı.
    if (pid != GetCurrentProcessId()) {
        Wh_Log(L"RunOnWindowThread: window %p belongs to another process",
               hwnd);
        return false;
    }
    if (threadId == GetCurrentThreadId()) {
        fn();
        return true;
    }
    if (!g_runMsg) {
        Wh_Log(L"RunOnWindowThread: message not registered");
        return false;
    }

    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunCallWndProc, nullptr,
                                   threadId);
    if (!hook) {
        Wh_Log(L"RunOnWindowThread: SetWindowsHookExW failed (%u)",
               GetLastError());
        return false;
    }

    auto* req = new RunRequest;
    req->fn = std::move(fn);

    DWORD_PTR result = 0;
    LRESULT sent = SendMessageTimeoutW(
        hwnd, g_runMsg, 0, reinterpret_cast<LPARAM>(req),
        SMTO_NORMAL | SMTO_ABORTIFHUNG, kRunTimeoutMs, &result);
    DWORD sendError = sent ? 0 : GetLastError();
    UnhookWindowsHookEx(hook);

    int expected = kRunPending;
    if (req->state.compare_exchange_strong(expected, kRunAbandoned)) {
        if (sent) {
            Wh_Log(L"RunOnWindowThread: hook did not run for %p", hwnd);
            delete req;
        } else {
            // Mesaj hedef kuyrukta kalmış olabilir ve ileride işlenirse req'e
            // dokunur. Abandoned durumu fn'in çalışmasını engeller; req
            // bilerek serbest bırakılmaz (nadir, küçük sızıntı).
            Wh_Log(L"RunOnWindowThread: SendMessageTimeout failed for %p (%u)",
                   hwnd, sendError);
        }
        return false;
    }

    // fn çalıştı ya da (zaman aşımına denk geldiyse) hâlâ çalışıyor. fn
    // çağıranın yığınına referans tutabileceği için bitmesini bekle.
    while (req->state.load() != kRunDone) {
        Sleep(1);
    }
    delete req;
    return true;
}

// ===== Nav tree =====

constexpr UINT_PTR kTreeId = 0xE7;  // ağaç subclass kimliği

std::mutex g_treesMutex;
std::unordered_set<HWND> g_trees;

// Ağaç başına durum. Ağaç subclass'ının dwRefData'sında tutulur; yalnızca
// ağacın kendi thread'inde okunur ve yazılır, bu yüzden kilit gerekmez.
struct TreeState {
    // hidePins açıkken CNscTree'nin kurduğu (ya da ağaçtan çıkardığımız)
    // state image list; ağaçta değil burada durur. Sahibi CNscTree'dir; biz
    // yalnızca geri koyarız, asla yok etmeyiz.
    HIMAGELIST savedStateList = nullptr;
};

LRESULT CALLBACK TreeSubclassProc(HWND, UINT, WPARAM, LPARAM, UINT_PTR,
                                  DWORD_PTR);

// Bağlıysa ağacın durumu, değilse nullptr. Durum yalnızca ağacın kendi
// thread'inde kullanılabileceği için başka bir thread'den nullptr döner.
TreeState* GetTreeState(HWND tree) {
    DWORD_PTR ref = 0;
    if (!tree ||
        GetWindowThreadProcessId(tree, nullptr) != GetCurrentThreadId() ||
        !GetWindowSubclass(tree, TreeSubclassProc, kTreeId, &ref)) {
        return nullptr;
    }
    return reinterpret_cast<TreeState*>(ref);
}

bool HasClassName(HWND hwnd, const wchar_t* name) {
    if (!hwnd) {
        return false;
    }
    wchar_t buf[64];
    int len = GetClassNameW(hwnd, buf, ARRAYSIZE(buf));
    return len > 0 && _wcsicmp(buf, name) == 0;
}

bool IsNavTree(HWND hwnd, HWND parent) {
    return HasClassName(hwnd, WC_TREEVIEWW) &&
           HasClassName(parent, L"NamespaceTreeControl");
}

// ----- Pin ikonları -----
// Quick Access pin ikonları ağacın state image list'iyle çizilir. hidePins
// açıkken CNscTree'nin TVM_SETIMAGELIST(TVSIL_STATE) çağrıları subclass'ta
// yakalanır: liste ağaca kurulmaz, TreeState::savedStateList'te tutulur ve
// çağırana ağacın vereceği cevap (önceki liste) döner. Öğelerin stateImg
// bitlerine dokunulmaz. hidePins kapanınca saklı liste ağaca geri konur,
// böylece açık pencerelerde ikonlar hemen geri gelir.

// Kendi TVM_SETIMAGELIST çağrılarımız sürerken true: subclass onları yakalamaz.
thread_local bool t_ownStateListCall = false;

struct OwnStateListCall {
    bool previous = t_ownStateListCall;
    OwnStateListCall() { t_ownStateListCall = true; }
    ~OwnStateListCall() { t_ownStateListCall = previous; }
    OwnStateListCall(const OwnStateListCall&) = delete;
    OwnStateListCall& operator=(const OwnStateListCall&) = delete;
};

// ----- Sol menü seçim vurgusu -----
// Vurguyu comctl32'nin temalı TreeView'i uxtheme DrawThemeBackground ile
// çizer. Kanca (bkz. HookSoftSelection) yalnızca nav ağacının WM_PAINT /
// WM_PRINTCLIENT işlenirken müdahale eder; hangi ağacın boyandığı burada
// thread-local olarak tutulur.

thread_local HWND t_paintingTree = nullptr;

struct PaintingTreeScope {
    HWND previous = t_paintingTree;
    explicit PaintingTreeScope(HWND tree) { t_paintingTree = tree; }
    ~PaintingTreeScope() { t_paintingTree = previous; }
    PaintingTreeScope(const PaintingTreeScope&) = delete;
    PaintingTreeScope& operator=(const PaintingTreeScope&) = delete;
};

// Subclass'tan, hidePins açıkken gelen TVM_SETIMAGELIST(TVSIL_STATE) için.
// incoming saklanır, ağaçta liste varsa (bağlanmadan önce kurulmuş) çıkarılır;
// dönen değer ağacın vereceği "önceki liste"dir (CNscTree onu yok edebilir).
LRESULT OnSetStateImageList(HWND tree,
                            TreeState* state,
                            HIMAGELIST incoming) {
    HIMAGELIST inTree = TreeView_GetImageList(tree, TVSIL_STATE);
    if (inTree) {
        DefSubclassProc(tree, TVM_SETIMAGELIST, TVSIL_STATE, 0);
    }
    HIMAGELIST previous = state->savedStateList ? state->savedStateList : inTree;
    state->savedStateList = incoming;
    return reinterpret_cast<LRESULT>(previous);
}

// Pin ikonlarını geçerli ayara getirir. Ağacın thread'inde çağrılmalıdır
// (TVM_SETIMAGELIST başka thread'den gönderilmemeli).
// hidePins açıkken: ağaçta state image list varsa (mod yüklenmeden önce
// kurulmuş) çıkarılır ve saklanır. Kapalıyken: saklı liste varsa ve ağaçta o
// arada yeni bir liste yoksa geri konur.
void ApplyPinIcons(HWND tree) {
    TreeState* state = GetTreeState(tree);
    if (!state) {
        return;
    }
    OwnStateListCall own;
    HIMAGELIST current = TreeView_GetImageList(tree, TVSIL_STATE);
    if (GetConfig()->settings.hidePins) {
        if (current) {
            TreeView_SetImageList(tree, nullptr, TVSIL_STATE);
            state->savedStateList = current;
        }
        return;
    }
    if (state->savedStateList) {
        if (!current) {
            TreeView_SetImageList(tree, state->savedStateList, TVSIL_STATE);
        }
        state->savedStateList = nullptr;
    }
}

// Ağacın subclass'ını kaldırır ve durumunu serbest bırakır. Ağacın thread'inde
// çağrılmalıdır. windowDestroyed, pencerenin WM_NCDESTROY'unda true verilir:
// yok olan ağaca image list geri konmaz.
void DetachTree(HWND tree, bool windowDestroyed = false) {
    TreeState* state = GetTreeState(tree);
    if (state && state->savedStateList && !windowDestroyed) {
        OwnStateListCall own;
        if (!TreeView_GetImageList(tree, TVSIL_STATE)) {
            TreeView_SetImageList(tree, state->savedStateList, TVSIL_STATE);
        }
        state->savedStateList = nullptr;
    }
    RemoveWindowSubclass(tree, TreeSubclassProc, kTreeId);
    delete state;
    std::lock_guard<std::mutex> lock(g_treesMutex);
    g_trees.erase(tree);
}

LRESULT CALLBACK TreeSubclassProc(HWND hwnd,
                                  UINT msg,
                                  WPARAM wParam,
                                  LPARAM lParam,
                                  UINT_PTR,
                                  DWORD_PTR refData) {
    auto* state = reinterpret_cast<TreeState*>(refData);
    switch (msg) {
        case TVM_SETIMAGELIST:
            if (wParam == TVSIL_STATE && state && !t_ownStateListCall &&
                !g_unloading.load() && GetConfig()->settings.hidePins) {
                return OnSetStateImageList(
                    hwnd, state, reinterpret_cast<HIMAGELIST>(lParam));
            }
            break;

        // Vurgu kancası yalnızca bu çağrılar sürerken müdahale eder.
        case WM_PAINT:
        case WM_PRINTCLIENT: {
            PaintingTreeScope paintScope(hwnd);
            return DefSubclassProc(hwnd, msg, wParam, lParam);
        }

        case WM_NCDESTROY:
            DetachTree(hwnd, true);
            break;
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

// Ağacın thread'inde çağrılmalıdır. Tekrar çağrılması zararsızdır.
void AttachTree(HWND tree) {
    if (GetTreeState(tree)) {
        return;
    }
    auto* state = new TreeState;
    if (!SetWindowSubclass(tree, TreeSubclassProc, kTreeId,
                           reinterpret_cast<DWORD_PTR>(state))) {
        Wh_Log(L"AttachTree: SetWindowSubclass failed for %p", tree);
        delete state;
        return;
    }
    std::lock_guard<std::mutex> lock(g_treesMutex);
    g_trees.insert(tree);
}

BOOL CALLBACK CollectNavTreesProc(HWND hwnd, LPARAM lParam) {
    if (IsNavTree(hwnd, GetAncestor(hwnd, GA_PARENT))) {
        reinterpret_cast<std::vector<HWND>*>(lParam)->push_back(hwnd);
    }
    return TRUE;
}

BOOL CALLBACK CollectCabinetsProc(HWND hwnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId() && HasClassName(hwnd, L"CabinetWClass")) {
        EnumChildWindows(hwnd, CollectNavTreesProc, lParam);
    }
    return TRUE;
}

// Bu süreçteki açık Explorer pencerelerinin nav ağaçlarında fn'i çağırır.
// Ağaçlar önce toplanır; fn hiçbir kilit tutulmadan çağrılır.
void ForEachNavTree(void (*fn)(HWND)) {
    std::vector<HWND> trees;
    EnumWindows(CollectCabinetsProc, reinterpret_cast<LPARAM>(&trees));
    for (HWND tree : trees) {
        fn(tree);
    }
}

// ===== Toolbar (command bar) =====
// Explorer'ın üst bölümü (tablar, adres satırı, toolbar) bir WinUI 3 XAML
// island'ıdır. Her pencerede XamlIslandViewAdapter::Create
// (Windows.UI.FileExplorer.dll) island'ı eşzamanlı kurar: toolbar'ı
// CommandBarViewAdapter::InitializeCommandBar'dan, adres satırını
// NavBarViewAdapter::InitializeAdapter'dan alır ve bir Grid'in satırlarına
// koyar. Kancalar bu iki fonksiyonun döndürdüğü elemanları yakalar; toolbar
// daha ağaca eklenmeden Collapsed yapılır, adres satırı onun satırını da
// kaplar. XAML Diagnostics kullanılmaz: o, kapanan pencerelerin elemanlarını
// süreç boyunca bellekte tutuyordu.
//
// Island yüksekliği içerikten değil get_DesiredSizeInPhysicalPixels'ten gelir;
// kanca onu yalnızca toolbar'ı gerçekten gizlenmiş pencerelerde küçültür.
// Create, Destroy ve get_DesiredSizeInPhysicalPixels aynı arayüzdedir
// (IXamlIslandViewAdapter), bu yüzden üçünde de pThis aynı değerdir ve
// pencerenin anahtarı olarak kullanılır.
//
// Mod yüklenmeden önce kurulmuş pencerelerin elemanları bilinmez; onlara
// dokunulmaz, toolbar yeniden açılınca gizlenir.

namespace wux = winrt::Microsoft::UI::Xaml;

// Explorer'ın 136 birimlik üst bölümünden toolbar satırı çıkınca kalan
// yükseklik (değerler: File Explorer Styler, NoCommandBar teması).
constexpr int kFrameHeightDefault = 136;
constexpr int kFrameHeightNoCommandBar = 87;

// Bir pencerenin elemanları ve değiştirmeden önceki değerleri. Yalnızca
// pencerenin kendi UI thread'inde kullanılır ve yok edilir.
struct Toolbar {
    HWND host = nullptr;
    winrt::weak_ref<wux::FrameworkElement> commandBar;
    winrt::weak_ref<wux::FrameworkElement> navBar;
    bool hidden = false;
    bool navStretched = false;
    int navRowSpan = 1;
    wux::Thickness navMargin{};
};

std::mutex g_toolbarsMutex;
std::unordered_map<void*, std::shared_ptr<Toolbar>> g_toolbars;

// Bu thread'de süren XamlIslandViewAdapter::Create'in penceresi.
thread_local Toolbar* t_creatingToolbar = nullptr;

std::shared_ptr<Toolbar> FindToolbar(void* adapter) {
    std::lock_guard<std::mutex> lock(g_toolbarsMutex);
    auto it = g_toolbars.find(adapter);
    return it == g_toolbars.end() ? nullptr : it->second;
}

// Toolbar'ı gizler ya da geri getirir; ikinci çağrılar zararsızdır. Adres
// satırı henüz yoksa (kurulum sürüyor) yalnızca toolbar değişir.
void ApplyToolbar(Toolbar& toolbar, bool hide) {
    try {
        auto commandBar = toolbar.commandBar.get();
        if (!commandBar) {
            return;
        }
        if (toolbar.hidden != hide) {
            commandBar.Visibility(hide ? wux::Visibility::Collapsed
                                       : wux::Visibility::Visible);
            toolbar.hidden = hide;
        }
        auto navBar = toolbar.navBar.get();
        if (!navBar || toolbar.navStretched == hide) {
            return;
        }
        if (hide) {
            toolbar.navRowSpan = wux::Controls::Grid::GetRowSpan(navBar);
            toolbar.navMargin = navBar.Margin();
            wux::Controls::Grid::SetRowSpan(navBar, 2);
            navBar.Margin({0, 0, 0, 1});
        } else {
            wux::Controls::Grid::SetRowSpan(navBar, toolbar.navRowSpan);
            navBar.Margin(toolbar.navMargin);
        }
        toolbar.navStretched = hide;
    } catch (...) {
        Wh_Log(L"toolbar: applying failed (0x%08X)",
               static_cast<unsigned>(winrt::to_hresult()));
    }
}

using XamlIslandViewAdapter_Create_t = HRESULT (*)(void*, HWND);
XamlIslandViewAdapter_Create_t XamlIslandViewAdapter_Create_Original;

HRESULT XamlIslandViewAdapter_Create_Hook(void* pThis, HWND host) {
    if (g_unloading.load()) {
        return XamlIslandViewAdapter_Create_Original(pThis, host);
    }
    auto toolbar = std::make_shared<Toolbar>();
    toolbar->host = host;
    {
        std::lock_guard<std::mutex> lock(g_toolbarsMutex);
        g_toolbars.insert_or_assign(pThis, toolbar);
    }
    Toolbar* previous = std::exchange(t_creatingToolbar, toolbar.get());
    HRESULT hr = XamlIslandViewAdapter_Create_Original(pThis, host);
    t_creatingToolbar = previous;
    return hr;
}

using XamlIslandViewAdapter_Destroy_t = HRESULT (*)(void*);
XamlIslandViewAdapter_Destroy_t XamlIslandViewAdapter_Destroy_Original;

HRESULT XamlIslandViewAdapter_Destroy_Hook(void* pThis) {
    std::shared_ptr<Toolbar> toolbar;  // kilidin dışında yok edilir
    {
        std::lock_guard<std::mutex> lock(g_toolbarsMutex);
        auto it = g_toolbars.find(pThis);
        if (it != g_toolbars.end()) {
            toolbar = std::move(it->second);
            g_toolbars.erase(it);
        }
    }
    return XamlIslandViewAdapter_Destroy_Original(pThis);
}

using XamlIslandViewAdapter_get_DesiredSizeInPhysicalPixels_t =
    HRESULT (*)(void*, SIZE*);
XamlIslandViewAdapter_get_DesiredSizeInPhysicalPixels_t
    XamlIslandViewAdapter_get_DesiredSizeInPhysicalPixels_Original;

HRESULT XamlIslandViewAdapter_get_DesiredSizeInPhysicalPixels_Hook(
    void* pThis,
    SIZE* size) {
    HRESULT hr =
        XamlIslandViewAdapter_get_DesiredSizeInPhysicalPixels_Original(pThis,
                                                                       size);
    if (SUCCEEDED(hr) && size && size->cy > 0 && !g_unloading.load()) {
        auto toolbar = FindToolbar(pThis);
        if (toolbar && toolbar->hidden) {
            size->cy =
                MulDiv(size->cy, kFrameHeightNoCommandBar, kFrameHeightDefault);
        }
    }
    return hr;
}

// x64 ABI: ikisi de FrameworkElement'i değer olarak döndürür; çağıranın
// ayırdığı sonuç yeri (result) this'ten sonraki gizli parametredir ve geri
// döndürülür. Diğer parametrelere dokunulmaz. Orijinal bir C++ istisnası
// fırlatabilir, bu yüzden çağrı sırasında yıkıcısı olan yerel nesne tutulmaz.
using CommandBarViewAdapter_InitializeCommandBar_t =
    void** (*)(void*, void**, HWND, IUnknown*, void*, void*);
CommandBarViewAdapter_InitializeCommandBar_t
    CommandBarViewAdapter_InitializeCommandBar_Original;

using NavBarViewAdapter_InitializeAdapter_t =
    void** (*)(void*, void**, HWND, IUnknown*, void*, void*, void*);
NavBarViewAdapter_InitializeAdapter_t NavBarViewAdapter_InitializeAdapter_Original;

void OnToolbarElement(winrt::weak_ref<wux::FrameworkElement> Toolbar::*slot,
                      void** result) {
    Toolbar* toolbar = t_creatingToolbar;
    if (!toolbar || !result || !*result || g_unloading.load()) {
        return;
    }
    try {
        wux::FrameworkElement element{nullptr};
        winrt::copy_from_abi(element, *result);
        toolbar->*slot = winrt::make_weak(element);
    } catch (...) {
        Wh_Log(L"toolbar: element not tracked (0x%08X)",
               static_cast<unsigned>(winrt::to_hresult()));
        return;
    }
    if (GetConfig()->settings.hideCommandBar) {
        ApplyToolbar(*toolbar, true);
    }
}

void** CommandBarViewAdapter_InitializeCommandBar_Hook(void* pThis,
                                                       void** result,
                                                       HWND host,
                                                       IUnknown* site,
                                                       void* statics,
                                                       void* childWindow) {
    void** ret = CommandBarViewAdapter_InitializeCommandBar_Original(
        pThis, result, host, site, statics, childWindow);
    OnToolbarElement(&Toolbar::commandBar, ret);
    return ret;
}

void** NavBarViewAdapter_InitializeAdapter_Hook(void* pThis,
                                                void** result,
                                                HWND host,
                                                IUnknown* site,
                                                void* statics,
                                                void* controller,
                                                void* childWindow) {
    void** ret = NavBarViewAdapter_InitializeAdapter_Original(
        pThis, result, host, site, statics, controller, childWindow);
    OnToolbarElement(&Toolbar::navBar, ret);
    return ret;
}

// Sembollerden biri bulunamazsa hiçbiri kancalanmaz: toolbar görünür kalır.
void HookToolbar() {
    HMODULE module = GetModuleHandleW(L"Windows.UI.FileExplorer.dll");
    if (!module) {
        module = LoadLibraryExW(L"Windows.UI.FileExplorer.dll", nullptr,
                                LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!module) {
        Wh_Log(L"toolbar hooks unavailable (module not loaded)");
        return;
    }
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {L"public: virtual long __cdecl XamlIslandViewAdapter::Create("
             L"struct HWND__ *)"},
            &XamlIslandViewAdapter_Create_Original,
            XamlIslandViewAdapter_Create_Hook,
            false,
        },
        {
            {L"public: virtual long __cdecl "
             L"XamlIslandViewAdapter::Destroy(void)"},
            &XamlIslandViewAdapter_Destroy_Original,
            XamlIslandViewAdapter_Destroy_Hook,
            false,
        },
        {
            {L"public: virtual long __cdecl "
             L"XamlIslandViewAdapter::get_DesiredSizeInPhysicalPixels(struct "
             L"tagSIZE *)"},
            &XamlIslandViewAdapter_get_DesiredSizeInPhysicalPixels_Original,
            XamlIslandViewAdapter_get_DesiredSizeInPhysicalPixels_Hook,
            false,
        },
        {
            {L"public: struct winrt::Microsoft::UI::Xaml::FrameworkElement "
             L"__cdecl CommandBarViewAdapter::InitializeCommandBar(struct "
             L"HWND__ *,struct IUnknown *,struct winrt::WindowsUdk::UI::Shell"
             L"::IFileExplorerCommandBarExtensionStatics,struct winrt::Windows"
             L"::Internal::Shell::XamlExplorerHost::"
             L"XamlExplorerHostChildWindow_WASDK)"},
            &CommandBarViewAdapter_InitializeCommandBar_Original,
            CommandBarViewAdapter_InitializeCommandBar_Hook,
            false,
        },
        {
            {L"public: struct winrt::Microsoft::UI::Xaml::FrameworkElement "
             L"__cdecl NavBarViewAdapter::InitializeAdapter(struct HWND__ *,"
             L"struct IUnknown *,struct winrt::WindowsUdk::UI::Shell::"
             L"IFileExplorerNavigationContentExtensionStatics const &,struct "
             L"winrt::WindowsUdk::UI::Shell::FileExplorerCommandBarController "
             L"const &,struct winrt::Windows::Internal::Shell::"
             L"XamlExplorerHost::XamlExplorerHostChildWindow_WASDK)"},
            &NavBarViewAdapter_InitializeAdapter_Original,
            NavBarViewAdapter_InitializeAdapter_Hook,
            false,
        },
    };
    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks))) {
        Wh_Log(L"toolbar hooks unavailable");
    }
}

// Explorer'a pencereyi yeniden ölçtürür (island yüksekliği değişti).
BOOL CALLBACK NudgeExplorerProc(HWND hwnd, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId() && HasClassName(hwnd, L"CabinetWClass") &&
        !IsIconic(hwnd)) {
        RECT rc;
        if (GetClientRect(hwnd, &rc)) {
            PostMessageW(hwnd, WM_SIZE,
                         IsZoomed(hwnd) ? SIZE_MAXIMIZED : SIZE_RESTORED,
                         MAKELPARAM(rc.right - rc.left, rc.bottom - rc.top));
        }
    }
    return TRUE;
}

// Explorer cam (DWM) bölgesini ilk düzende kurar ve island'ın yüksekliği
// sonradan değişince güncellemez. Island küçülürse eski bölgede kalan şeritteki
// GDI yazıları şeffaf çizilir ve hiçbir yeniden boyama bunu düzeltmez; bölge
// island'ın yeni alt kenarına çekilir ve pencere yeniden boyatılır.
using GlassMap = std::unordered_map<HWND, int>;

BOOL CALLBACK RefreshGlassProc(HWND hwnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId() || !HasClassName(hwnd, L"CabinetWClass") ||
        !IsWindowVisible(hwnd) || IsIconic(hwnd)) {
        return TRUE;
    }
    HWND island = FindWindowExW(
        hwnd, nullptr, L"Microsoft.UI.Content.DesktopChildSiteBridge", nullptr);
    RECT client, rc;
    if (!island || !GetClientRect(hwnd, &client) || !GetWindowRect(island, &rc)) {
        return TRUE;
    }
    MapWindowPoints(HWND_DESKTOP, hwnd, reinterpret_cast<POINT*>(&rc), 2);
    std::optional<int> top = GlassTop(rc, client.bottom - client.top);
    if (!top) {
        return TRUE;
    }
    auto& applied = *reinterpret_cast<GlassMap*>(lParam);
    auto it = applied.find(hwnd);
    if (it != applied.end() && it->second == *top) {
        return TRUE;
    }
    applied[hwnd] = *top;
    MARGINS margins{0, 0, *top, 0};
    HRESULT hr = DwmExtendFrameIntoClientArea(hwnd, &margins);
    if (FAILED(hr)) {
        Wh_Log(L"DwmExtendFrameIntoClientArea failed (0x%08X)",
               static_cast<unsigned>(hr));
    }
    RedrawWindow(hwnd, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    return TRUE;
}

constexpr DWORD kGlassRefreshMs = 50;
constexpr int kGlassRefreshPasses = 6;

// Toolbar'ı açık pencerelerde gizler ya da geri getirir ve pencereleri yeniden
// ölçtürür. UI thread'lerinden çağrılmaz. release: kayıtlar da silinir (mod
// kapanıyor).
void ApplyToolbars(bool hide, bool release) {
    std::vector<std::pair<void*, HWND>> windows;
    {
        std::lock_guard<std::mutex> lock(g_toolbarsMutex);
        for (const auto& [adapter, toolbar] : g_toolbars) {
            windows.emplace_back(adapter, toolbar->host);
        }
    }
    std::atomic<bool> changed{false};
    for (auto [adapter, host] : windows) {
        RunOnWindowThread(host, [adapter, hide, release, &changed] {
            auto toolbar = FindToolbar(adapter);
            if (!toolbar) {
                return;  // pencere bu arada kapandı
            }
            bool before = toolbar->hidden;
            ApplyToolbar(*toolbar, hide);
            if (toolbar->hidden != before) {
                changed.store(true);
            }
            if (release) {
                std::lock_guard<std::mutex> lock(g_toolbarsMutex);
                g_toolbars.erase(adapter);
            }
        });
    }
    if (!changed.load()) {
        return;
    }
    EnumWindows(NudgeExplorerProc, 0);
    // WM_SIZE eşzamansız işlenir; yeni düzen oturana kadar kısa aralıklarla
    // bakılır.
    GlassMap applied;
    for (int i = 0; i < kGlassRefreshPasses; i++) {
        Sleep(kGlassRefreshMs);
        EnumWindows(RefreshGlassProc, reinterpret_cast<LPARAM>(&applied));
    }
}

// ===== Hooks =====

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;

HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle,
                                 LPCWSTR lpClassName,
                                 LPCWSTR lpWindowName,
                                 DWORD dwStyle,
                                 int X,
                                 int Y,
                                 int nWidth,
                                 int nHeight,
                                 HWND hWndParent,
                                 HMENU hMenu,
                                 HINSTANCE hInstance,
                                 LPVOID lpParam) {
    HWND hwnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                         dwStyle, X, Y, nWidth, nHeight,
                                         hWndParent, hMenu, hInstance, lpParam);
    if (!hwnd || g_unloading.load()) {
        return hwnd;
    }
    // Pencereyi oluşturan thread'deyiz, doğrudan subclass edilebilir.
    if (hWndParent && (dwStyle & WS_CHILD) && IsNavTree(hwnd, hWndParent)) {
        AttachTree(hwnd);
        // CNscTree state image list'ini genelde ağaç oluştuktan sonra kurar
        // (subclass yakalar); oluşturma sırasında kurulduysa burada çıkarılır.
        ApplyPinIcons(hwnd);
    }
    return hwnd;
}

// Pin ikonları için ExplorerFrame.dll'deki CNscTree::SetStateImageList sembol
// kancası kullanılmaz: kanca listeyi hiç kurdurmadığı için hidePins
// kapatılınca açık pencerelerde geri konacak bir liste kalmıyordu. Ağaç
// subclass'ı TVM_SETIMAGELIST(TVSIL_STATE)'i yakalar (bkz. Pin ikonları); her
// nav ağacı CreateWindowExW kancasında ya da Wh_ModAfterInit'te bağlandığı için
// aynı ağaçları kapsar ve sembol indirmesi gerektirmez.

// ----- Sol menü ayraçları -----
// CNscTree::DrawDivider (ExplorerFrame.dll) yatay ayraçları kendi kalemiyle
// (CreatePen + Polyline) çizer. DrawDivider kancası yalnızca "şu an ayraç
// çiziyoruz" bayrağını kurar; CreatePen kancası bu bayrak varken kalemin
// rengini değiştirir. Kalınlık ve kenar boşlukları değişmez.

// DrawDivider çağrısı sürerken (o thread'de) true.
thread_local bool t_inDrawDivider = false;

struct DividerScope {
    bool previous;
    DividerScope() : previous(t_inDrawDivider) { t_inDrawDivider = true; }
    ~DividerScope() { t_inDrawDivider = previous; }
    DividerScope(const DividerScope&) = delete;
    DividerScope& operator=(const DividerScope&) = delete;
};

// Açık/koyu tema bilgisi kayıt defterinden okunur; boyama yolunda her
// CreatePen'de kayıt defterine gidilmesin diye en çok 2 sn'de bir yenilenir.
// Değer 0 ise henüz okunmadı (Wh_ModInit ve ayar değişikliği sıfırlar).
constexpr unsigned long long kThemeRefreshMs = 2000;
std::atomic<bool> g_lightTheme{true};
std::atomic<unsigned long long> g_lightThemeCheckedAt{0};

bool ReadLightThemeFromRegistry() {
    DWORD value = 1;
    DWORD size = sizeof(value);
    LSTATUS status = RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size);
    // Değer yoksa (ya da okunamazsa) açık tema sayılır.
    return status != ERROR_SUCCESS || value != 0;
}

bool IsLightTheme() {
    unsigned long long now = GetTickCount64();
    unsigned long long last = g_lightThemeCheckedAt.load();
    if (last == 0 || RetryDelay(now, last, kThemeRefreshMs) == 0) {
        g_lightTheme.store(ReadLightThemeFromRegistry());
        g_lightThemeCheckedAt.store(now ? now : 1);
    }
    return g_lightTheme.load();
}

using CreatePen_t = decltype(&CreatePen);
CreatePen_t CreatePen_Original;

HPEN WINAPI CreatePen_Hook(int iStyle, int cWidth, COLORREF color) {
    if (t_inDrawDivider && !g_unloading.load() &&
        GetConfig()->settings.subtleDividers) {
        if (auto override = DividerColorOverride(true, IsLightTheme())) {
            color = *override;
        }
    }
    return CreatePen_Original(iStyle, cWidth, color);
}

using CNscTree_DrawDivider_t = void (*)(void*, HDC, HTREEITEM);
CNscTree_DrawDivider_t CNscTree_DrawDivider_Original;

void CNscTree_DrawDivider_Hook(void* pThis, HDC hdc, HTREEITEM item) {
    DividerScope scope;
    CNscTree_DrawDivider_Original(pThis, hdc, item);
}

// Sembol bulunamazsa özellik kapalı kalır (CreatePen kancası da kurulmaz).
void HookDividers() {
    HMODULE module = GetModuleHandleW(L"ExplorerFrame.dll");
    if (!module) {
        module = LoadLibraryExW(L"ExplorerFrame.dll", nullptr,
                                LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!module) {
        Wh_Log(L"divider hook unavailable");
        return;
    }
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {L"private: void __cdecl CNscTree::DrawDivider(struct HDC__ *,"
             L"struct _TREEITEM *)"},
            &CNscTree_DrawDivider_Original,
            CNscTree_DrawDivider_Hook,
            false,
        },
    };
    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks))) {
        Wh_Log(L"divider hook unavailable");
        return;
    }
    if (!WindhawkUtils::SetFunctionHook(CreatePen, CreatePen_Hook,
                                        &CreatePen_Original)) {
        Wh_Log(L"divider hook unavailable (CreatePen)");
    }
}

// ----- Sol menü seçim vurgusu: kancalar -----
// TreeView öğe vurgusu uxtheme'in DrawThemeBackground(Ex) çağrısıyla çizilir
// (TVP_TREEITEM). Yalnızca nav ağacı boyanırken (t_paintingTree), ayar açık ve
// tema açıkken, hover/seçili durumlarında yerine yumuşak bir yuvarlak dikdörtgen
// çizilir; diğer her şey doğrudan orijinale geçer.

// Müdahale edilecek çağrıysa kendi vurgumuzu çizer ve true döner. clipRect
// null olabilir.
bool DrawSoftSelection(HDC hdc,
                       int partId,
                       int stateId,
                       const RECT* rect,
                       const RECT* clipRect) {
    if (!t_paintingTree || !hdc || !rect || g_unloading.load()) {
        return false;
    }
    auto color = SoftSelectionColor(GetConfig()->settings.softSelection,
                                    IsLightTheme(), partId, stateId);
    if (!color) {
        return false;
    }
    int dpi = static_cast<int>(GetDpiForWindow(t_paintingTree));
    RECT fill = SoftSelectionRect(*rect, dpi);
    int diameter = 2 * SoftSelectionRadius(dpi);

    int saved = SaveDC(hdc);
    if (clipRect) {
        IntersectClipRect(hdc, clipRect->left, clipRect->top, clipRect->right,
                          clipRect->bottom);
    }
    HBRUSH brush = CreateSolidBrush(*color);
    HPEN pen = CreatePen(PS_SOLID, 1, *color);
    if (brush && pen) {
        HGDIOBJ oldBrush = SelectObject(hdc, brush);
        HGDIOBJ oldPen = SelectObject(hdc, pen);
        RoundRect(hdc, fill.left, fill.top, fill.right, fill.bottom, diameter,
                  diameter);
        SelectObject(hdc, oldPen);
        SelectObject(hdc, oldBrush);
    }
    if (pen) {
        DeleteObject(pen);
    }
    if (brush) {
        DeleteObject(brush);
    }
    if (saved) {
        RestoreDC(hdc, saved);
    }
    return brush && pen;
}

// ----- Sütun başlığı alt çizgisi: kancalar -----
// Ayrıntılar görünümünün başlığı DirectUI ile çizilir (SysHeader32 yok); başlık
// öğeleri uxtheme'in "Header" sınıfıyla (HP_HEADERITEM) DrawThemeBackground'a
// gelir. OpenThemeData* "Header" sınıfı için bir HTHEME döndürünce tutamaç
// kaydedilir (CloseThemeData'da silinir); mevcut DrawThemeBackground(Ex)
// kancaları kayıtlı bir tutamaçla gelen HP_HEADERITEM çizimine orijinalden
// sonra alt kenara 1 piksellik çizgi ekler. Aynı tutamaç birden çok kez
// döndürülebildiği için kayıt sayaçlıdır. Mod etkinleşmeden önce açılmış
// tutamaçlar bilinmez; o pencereler yeniden açılınca çizgi görünür.

constexpr COLORREF kHeaderUnderlineColor = RGB(0xE5, 0xE5, 0xE5);

std::shared_mutex g_headerThemesMutex;
std::unordered_map<HTHEME, int> g_headerThemes;

bool IsHeaderTheme(HTHEME theme) {
    std::shared_lock<std::shared_mutex> lock(g_headerThemesMutex);
    return g_headerThemes.count(theme) != 0;
}

void RecordTheme(HTHEME theme, LPCWSTR classList) {
    if (!theme) {
        return;
    }
    bool header = classList && IsHeaderThemeClass(classList);
    std::unique_lock<std::shared_mutex> lock(g_headerThemesMutex);
    if (header) {
        g_headerThemes[theme]++;
    } else {
        // Tutamaç yeniden kullanıldıysa eski "Header" kaydı geçersizdir.
        g_headerThemes.erase(theme);
    }
}

void ForgetTheme(HTHEME theme) {
    if (!theme) {
        return;
    }
    std::unique_lock<std::shared_mutex> lock(g_headerThemesMutex);
    auto it = g_headerThemes.find(theme);
    if (it != g_headerThemes.end() && --it->second <= 0) {
        g_headerThemes.erase(it);
    }
}

using OpenThemeData_t = HTHEME(WINAPI*)(HWND, LPCWSTR);
using OpenThemeDataForDpi_t = HTHEME(WINAPI*)(HWND, LPCWSTR, UINT);
using OpenThemeDataEx_t = HTHEME(WINAPI*)(HWND, LPCWSTR, DWORD);
using CloseThemeData_t = HRESULT(WINAPI*)(HTHEME);
OpenThemeData_t OpenThemeData_Original;
OpenThemeDataForDpi_t OpenThemeDataForDpi_Original;
OpenThemeDataEx_t OpenThemeDataEx_Original;
CloseThemeData_t CloseThemeData_Original;

HTHEME WINAPI OpenThemeData_Hook(HWND hwnd, LPCWSTR classList) {
    HTHEME theme = OpenThemeData_Original(hwnd, classList);
    RecordTheme(theme, classList);
    return theme;
}

HTHEME WINAPI OpenThemeDataForDpi_Hook(HWND hwnd, LPCWSTR classList, UINT dpi) {
    HTHEME theme = OpenThemeDataForDpi_Original(hwnd, classList, dpi);
    RecordTheme(theme, classList);
    return theme;
}

HTHEME WINAPI OpenThemeDataEx_Hook(HWND hwnd, LPCWSTR classList, DWORD flags) {
    HTHEME theme = OpenThemeDataEx_Original(hwnd, classList, flags);
    RecordTheme(theme, classList);
    return theme;
}

HRESULT WINAPI CloseThemeData_Hook(HTHEME theme) {
    // Kapanmadan önce silinir: kapandıktan sonra tutamaç başka bir açılışta
    // yeniden kullanılabilir.
    ForgetTheme(theme);
    return CloseThemeData_Original(theme);
}

// Başlık öğesinin alt kenarına çizgiyi çizer (orijinal çizimden sonra).
// clipRect null olabilir.
void DrawHeaderUnderline(HTHEME theme,
                         HDC hdc,
                         int partId,
                         const RECT* rect,
                         const RECT* clipRect) {
    if (partId != kHpHeaderItem || !hdc || !rect || g_unloading.load() ||
        !IsHeaderTheme(theme) || !GetConfig()->settings.headerUnderline ||
        !IsLightTheme()) {
        return;
    }
    RECT line = HeaderUnderlineRect(*rect);
    if (clipRect && !IntersectRect(&line, &line, clipRect)) {
        return;
    }
    if (IsRectEmpty(&line)) {
        return;
    }
    if (HBRUSH brush = CreateSolidBrush(kHeaderUnderlineColor)) {
        FillRect(hdc, &line, brush);
        DeleteObject(brush);
    }
}

// OpenThemeDataForDpi eski sürümlerde olmayabilir; bulunmayan kanca atlanır.
void HookHeaderThemes() {
    {
        std::unique_lock<std::shared_mutex> lock(g_headerThemesMutex);
        g_headerThemes.clear();
    }
    HMODULE module = GetModuleHandleW(L"uxtheme.dll");
    if (!module) {
        module = LoadLibraryExW(L"uxtheme.dll", nullptr,
                                LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!module) {
        Wh_Log(L"header underline hook unavailable");
        return;
    }
    auto open = reinterpret_cast<OpenThemeData_t>(
        GetProcAddress(module, "OpenThemeData"));
    auto openForDpi = reinterpret_cast<OpenThemeDataForDpi_t>(
        GetProcAddress(module, "OpenThemeDataForDpi"));
    auto openEx = reinterpret_cast<OpenThemeDataEx_t>(
        GetProcAddress(module, "OpenThemeDataEx"));
    auto close = reinterpret_cast<CloseThemeData_t>(
        GetProcAddress(module, "CloseThemeData"));
    bool ok = false;
    if (open && WindhawkUtils::SetFunctionHook(open, OpenThemeData_Hook,
                                               &OpenThemeData_Original)) {
        ok = true;
    }
    if (openForDpi &&
        WindhawkUtils::SetFunctionHook(openForDpi, OpenThemeDataForDpi_Hook,
                                       &OpenThemeDataForDpi_Original)) {
        ok = true;
    }
    if (openEx && WindhawkUtils::SetFunctionHook(openEx, OpenThemeDataEx_Hook,
                                                 &OpenThemeDataEx_Original)) {
        ok = true;
    }
    if (!ok || !close ||
        !WindhawkUtils::SetFunctionHook(close, CloseThemeData_Hook,
                                        &CloseThemeData_Original)) {
        Wh_Log(L"header underline hook unavailable");
    }
}

// ----- Dosya listesi ve status bar çizgileri -----
// Explorer penceresinde CabinetWClass > ShellTabWindowClass >
// DUIViewWndClassName > DirectUIHWND ("dış DirectUI") bulunur. Çocukları
// CtrlNotifySink'lerdir: biri nav pane'i (NamespaceTreeControl), biri
// SHELLDLL_DefView > DirectUIHWND'yi ("dosya listesi") taşır. Status bar dış
// DirectUI'nin kendisinin çizdiği, bu çocukların altında kalan şerittir
// (msctls_statusbar32 gizlidir).
// DirectUI pencereyi oluşturduktan sonra kendi pencere yordamını kurar
// (SetWindowLongPtr GWLP_WNDPROC) ve comctl32'nin subclass zincirini çağırmaz;
// bir subclass WM_PAINT'i hiç görmez. Bu yüzden user32 BeginPaint/EndPaint
// süreç genelinde kancalanır; başka pencereler için kancalar yalnızca sınıf
// adına bakıp geçer:
//   - BeginPaint (iki pencere): orijinalden sonra pencere ve rcPaint bu
//     thread'in boyama yığınına konur. DrawThemeBackground(Ex) kancaları:
//       * dosya listesi çerçevesinde kayıtlı "Header" tutamacıyla gelen
//         HP_HEADERITEM çizimlerini başlık geometrisine toplar;
//       * dış DirectUI çerçevesinde (açık tema) status bar şeridindeki küçük
//         çizimleri (görünüm düğmelerinin seçim kutusu) her kenardan 2 DIP
//         küçültür: kutu şeridin tam yüksekliğinde çizilip üst çizgiyle
//         çakışıyor. Status bar'ın üst kenarı BeginPaint'te hesaplanır.
//   - EndPaint (iki pencere): orijinalden sonra çizgiler GetDCEx ile (istemci
//     koordinatlarında) üstüne çizilir:
//       * Dış DirectUI: CtrlNotifySink çocuklarının en alt kenarında tam
//         genişlikte yatay çizgi (status bar'ın üst kenarı). Çocuklar
//         pencerenin altına kadar iniyorsa (status bar kapalı) çizilmez.
//         Ayrıca nav pane ile dosya listesi arasındaki şeritte başlık alt
//         çizgisinin devamı (dosya listesinin başlık geometrisi biliniyorsa).
//       * Dosya listesi: son sütun başlığının sağ kenarı hizasında, başlığın
//         altından pencerenin altına kadar dikey çizgi. Başlığın alt kenarı
//         değişirse dış DirectUI'deki şerit yeniden boyatılır.
// Pencere başına durum (başlık geometrisi, son çizilen çizgi) HWND anahtarlı,
// kilitli bir haritada tutulur: boyama her pencerenin kendi UI thread'inde,
// ayar değişikliği başka bir thread'de olur. WM_NCDESTROY görülmediği için
// ölü pencerelerin kayıtları yeni bir pencere eklenirken (IsWindow) silinir.

constexpr COLORREF kContentBoxColor = kHeaderUnderlineColor;

enum class ContentKind { None, Outer, FileList };

struct ContentBoxState {
    ContentKind kind = ContentKind::None;
    // Yalnızca FileList: son bilinen başlık geometrisi (istemci koord.).
    HeaderGeometry header;
    // Son çizilen çizgi; yeri değişince eski şerit yeniden boyatılır.
    bool hasDrawn = false;
    RECT drawn{};
    // Yalnızca Outer: son çizilen başlık boşluğu parçası.
    bool hasGap = false;
    RECT gap{};
};

std::mutex g_contentBoxMutex;
std::unordered_map<HWND, ContentBoxState> g_contentBoxes;

// Bu thread'de süren BeginPaint/EndPaint çiftleri (iç içe boyamalar için
// yığın). Dosya listesi boyanırken başka bir pencere boyanırsa o pencere için
// yakalama yapmayan bir çerçeve eklenir; böylece başlık öğeleri yalnızca dosya
// listesinin kendi boyamasından toplanır.
struct PaintFrame {
    HWND hwnd = nullptr;
    // None: yakalama yapmayan çerçeve.
    ContentKind kind = ContentKind::None;
    // BeginPaint'in rcPaint'i (istemci koord.). Bellek DC'sine çizilen
    // öğeler, tamponun bu dikdörtgenin sol üst köşesinden başladığı
    // varsayımıyla istemci koordinatlarına çevrilir.
    RECT update{};
    // Yalnızca FileList: bu boyamada çizilen başlık öğeleri.
    HeaderGeometry drawn;
    // Yalnızca Outer (açık tema): status bar'ın üst kenarı (istemci koord.)
    // ve pencerenin DPI'ı; nullopt ise görünüm düğmeleri küçültülmez.
    std::optional<int> statusTop;
    int dpi = 96;
};

constexpr int kMaxPaintDepth = 8;
thread_local PaintFrame t_paintStack[kMaxPaintDepth];
thread_local int t_paintDepth = 0;
// Wh_ModInit'te artar: sabitlenmiş bir DLL yeniden başlatılınca önceki
// oturumdan kalan çerçeveler (EndPaint'i kancasız işlenmiş) yok sayılır.
std::atomic<unsigned> g_paintGeneration{0};
thread_local unsigned t_paintGeneration = 0;

void SyncPaintStack() {
    unsigned generation = g_paintGeneration.load(std::memory_order_relaxed);
    if (t_paintGeneration != generation) {
        t_paintGeneration = generation;
        t_paintDepth = 0;
    }
}

PaintFrame& PushPaint(HWND hwnd, ContentKind kind, const RECT& update) {
    SyncPaintStack();
    if (t_paintDepth >= kMaxPaintDepth) {
        // EndPaint'i gelmeyen çerçeveler birikti; yığın sıfırlanır.
        t_paintDepth = 0;
    }
    PaintFrame& frame = t_paintStack[t_paintDepth++];
    frame = PaintFrame{};
    frame.hwnd = hwnd;
    frame.kind = kind;
    frame.update = update;
    return frame;
}

// hwnd'nin en üstteki çerçevesini (ve üstünde kalmış eşsiz çerçeveleri)
// çıkarır.
bool PopPaint(HWND hwnd, PaintFrame* out) {
    SyncPaintStack();
    for (int i = t_paintDepth - 1; i >= 0; --i) {
        if (t_paintStack[i].hwnd == hwnd) {
            *out = t_paintStack[i];
            t_paintDepth = i;
            return true;
        }
    }
    return false;
}

// Bu thread'de en üstteki boyama çerçevesi kind türündense o, yoksa nullptr.
PaintFrame* CurrentPaint(ContentKind kind) {
    if (t_paintDepth <= 0 ||
        t_paintGeneration != g_paintGeneration.load(std::memory_order_relaxed)) {
        return nullptr;
    }
    PaintFrame* frame = &t_paintStack[t_paintDepth - 1];
    return frame->kind == kind ? frame : nullptr;
}

ContentKind ContentKindOf(HWND hwnd) {
    if (!HasClassName(hwnd, L"DirectUIHWND")) {
        return ContentKind::None;
    }
    HWND parent = GetAncestor(hwnd, GA_PARENT);
    if (HasClassName(parent, L"SHELLDLL_DefView")) {
        return ContentKind::FileList;
    }
    if (HasClassName(parent, L"DUIViewWndClassName")) {
        return ContentKind::Outer;
    }
    return ContentKind::None;
}

// g_contentBoxMutex tutulurken çağrılır. Kayıt yoksa (ya da tutamaç başka
// türden bir pencereye yeniden verildiyse) sıfırdan oluşturulur; yeni kayıt
// eklenmeden önce ölü pencerelerin kayıtları silinir.
ContentBoxState& ContentBoxStateLocked(HWND hwnd, ContentKind kind) {
    auto it = g_contentBoxes.find(hwnd);
    if (it != g_contentBoxes.end() && it->second.kind == kind) {
        return it->second;
    }
    if (it == g_contentBoxes.end()) {
        for (auto i = g_contentBoxes.begin(); i != g_contentBoxes.end();) {
            if (!IsWindow(i->first)) {
                i = g_contentBoxes.erase(i);
            } else {
                ++i;
            }
        }
    }
    ContentBoxState& state = g_contentBoxes[hwnd];
    state = ContentBoxState{};
    state.kind = kind;
    return state;
}

// Dış DirectUI'nin görünür CtrlNotifySink çocukları (istemci koord.).
struct OuterLayout {
    std::vector<RECT> childRects;
    // NamespaceTreeControl taşıyan (nav pane) çocuğun sağ kenarı.
    std::optional<int> navRight;
    // SHELLDLL_DefView > DirectUIHWND (dosya listesi) ve istemci alanı.
    HWND fileList = nullptr;
    RECT fileListRect{};
};

// Hiçbir çocuk SHELLDLL_DefView taşımıyorsa (dosya listesi olmayan bir
// DirectUI görünümü) boş döner.
OuterLayout ReadOuterLayout(HWND outer) {
    OuterLayout layout;
    bool hasDefView = false;
    for (HWND child = GetWindow(outer, GW_CHILD); child;
         child = GetWindow(child, GW_HWNDNEXT)) {
        if (!IsWindowVisible(child) || !HasClassName(child, L"CtrlNotifySink")) {
            continue;
        }
        RECT r;
        if (!GetWindowRect(child, &r)) {
            continue;
        }
        MapWindowPoints(HWND_DESKTOP, outer, reinterpret_cast<POINT*>(&r), 2);
        layout.childRects.push_back(r);
        if (HWND defView =
                FindWindowExW(child, nullptr, L"SHELLDLL_DefView", nullptr)) {
            hasDefView = true;
            HWND list = FindWindowExW(defView, nullptr, L"DirectUIHWND", nullptr);
            RECT lr;
            if (!layout.fileList && list && IsWindowVisible(list) &&
                GetClientRect(list, &lr)) {
                MapWindowPoints(list, outer, reinterpret_cast<POINT*>(&lr), 2);
                layout.fileList = list;
                layout.fileListRect = lr;
            }
        } else if (!layout.navRight &&
                   FindWindowExW(child, nullptr, L"NamespaceTreeControl",
                                 nullptr)) {
            layout.navRight = r.right;
        }
    }
    if (!hasDefView) {
        layout = OuterLayout{};
    }
    return layout;
}

// Dosya listesinin başlığı değişince (ilk kez bulundu, kayboldu, yüksekliği
// değişti) dış DirectUI'de nav pane ile dosya listesi arasındaki şerit yeniden
// boyatılır; EndPaint'te başlık boşluğu parçası yeni yerinde çizilir.
void InvalidateHeaderGap(HWND fileList) {
    HWND defView = GetAncestor(fileList, GA_PARENT);
    HWND sink = defView ? GetAncestor(defView, GA_PARENT) : nullptr;
    HWND outer = sink ? GetAncestor(sink, GA_PARENT) : nullptr;
    if (!HasClassName(sink, L"CtrlNotifySink") ||
        ContentKindOf(outer) != ContentKind::Outer) {
        return;
    }
    OuterLayout layout = ReadOuterLayout(outer);
    if (!layout.navRight || layout.fileList != fileList ||
        *layout.navRight >= layout.fileListRect.left) {
        return;
    }
    RECT strip{*layout.navRight, layout.fileListRect.top,
               layout.fileListRect.left, layout.fileListRect.bottom};
    InvalidateRect(outer, &strip, FALSE);
}

// EndPaint'ten sonra (pencerenin thread'inde): dosya listesinin başlık
// geometrisini bu boyamanın çerçevesiyle (frame, olabilir nullptr) günceller
// ve pencerenin çizgisini (tema açıksa) orijinal boyamanın üstüne çizer. Önceki
// çizgi başka yerdeyse o şerit yeniden boyatılır. Ayarın açık olduğu
// çağırandan bilinir.
void DrawContentBox(HWND hwnd, ContentKind kind, const PaintFrame* frame) {
    RECT client;
    if (!GetClientRect(hwnd, &client)) {
        return;
    }
    bool light = IsLightTheme();
    OuterLayout layout;
    if (light && kind == ContentKind::Outer) {
        layout = ReadOuterLayout(hwnd);
    }

    std::optional<RECT> line;
    std::optional<RECT> gap;
    std::optional<RECT> stale;
    std::optional<RECT> staleGap;
    bool headerChanged = false;
    HeaderGeometry header;
    {
        std::lock_guard<std::mutex> lock(g_contentBoxMutex);
        ContentBoxState& state = ContentBoxStateLocked(hwnd, kind);
        if (kind == ContentKind::FileList && frame) {
            HeaderGeometry next =
                NextHeaderGeometry(state.header, frame->drawn, frame->update);
            headerChanged =
                next.valid != state.header.valid ||
                (next.valid && next.bottom != state.header.bottom);
            state.header = next;
        }
        header = state.header;
        if (light) {
            if (kind == ContentKind::Outer) {
                line = StatusBorderRect(layout.childRects, client.right,
                                        client.bottom);
                if (layout.navRight && layout.fileList) {
                    auto it = g_contentBoxes.find(layout.fileList);
                    if (it != g_contentBoxes.end() &&
                        it->second.kind == ContentKind::FileList &&
                        it->second.header.valid) {
                        gap = HeaderGapRect(*layout.navRight,
                                            layout.fileListRect,
                                            it->second.header.bottom);
                    }
                }
            } else if (header.valid) {
                line = RightBorderRect(header.right, header.bottom,
                                       client.right, client.bottom);
            }
        }
        if (state.hasDrawn && (!line || !EqualRect(&state.drawn, &*line))) {
            stale = state.drawn;
        }
        state.hasDrawn = line.has_value();
        state.drawn = line ? *line : RECT{};
        if (state.hasGap && (!gap || !EqualRect(&state.gap, &*gap))) {
            staleGap = state.gap;
        }
        state.hasGap = gap.has_value();
        state.gap = gap ? *gap : RECT{};
    }

    if (line || gap) {
        if (HDC dc = GetDCEx(hwnd, nullptr,
                             DCX_CACHE | DCX_CLIPSIBLINGS | DCX_CLIPCHILDREN)) {
            if (HBRUSH brush = CreateSolidBrush(kContentBoxColor)) {
                if (line) {
                    FillRect(dc, &*line, brush);
                }
                if (gap) {
                    FillRect(dc, &*gap, brush);
                }
                DeleteObject(brush);
            }
            ReleaseDC(hwnd, dc);
        }
    }
    if (stale) {
        InvalidateRect(hwnd, &*stale, FALSE);
    }
    if (staleGap) {
        InvalidateRect(hwnd, &*staleGap, FALSE);
    }
    if (headerChanged && light) {
        InvalidateHeaderGap(hwnd);
    }
}

// Kayıtlı bir "Header" tutamacıyla dosya listesi boyanırken gelen
// HP_HEADERITEM çizimini (orijinalden sonra) başlık geometrisine ekler.
// Dikdörtgen DC'nin mantıksal koordinatlarındadır: önce aygıt koordinatlarına
// çevrilir. DC dosya listesinin kendisininse bunlar istemci koordinatlarıdır;
// başka bir pencereninse o pencereden eşlenir; bellek DC'siyse (DirectUI
// tamponu) tamponun BeginPaint'in rcPaint'inin sol üst köşesinden başladığı
// varsayılır.
// DC'nin mantıksal koordinatlarındaki rect'i boyanan pencerenin (paint)
// istemci koordinatlarına çevirir (yukarıdaki varsayımlarla).
bool DcRectToClient(HDC hdc,
                    const RECT& rect,
                    const PaintFrame& paint,
                    RECT* out) {
    POINT pts[2] = {{rect.left, rect.top}, {rect.right, rect.bottom}};
    if (!LPtoDP(hdc, pts, 2)) {
        return false;
    }
    HWND dcWindow = WindowFromDC(hdc);
    if (dcWindow == paint.hwnd) {
        // İstemci koordinatları zaten.
    } else if (dcWindow) {
        MapWindowPoints(dcWindow, paint.hwnd, pts, 2);
    } else {
        for (POINT& pt : pts) {
            pt.x += paint.update.left;
            pt.y += paint.update.top;
        }
    }
    *out = {std::min(pts[0].x, pts[1].x), std::min(pts[0].y, pts[1].y),
            std::max(pts[0].x, pts[1].x), std::max(pts[0].y, pts[1].y)};
    return true;
}

void CaptureHeaderItem(HTHEME theme, HDC hdc, int partId, const RECT* rect) {
    if (partId != kHpHeaderItem || !hdc || !rect || g_unloading.load()) {
        return;
    }
    PaintFrame* paint = CurrentPaint(ContentKind::FileList);
    if (!paint || !IsHeaderTheme(theme) || !GetConfig()->settings.contentBox) {
        return;
    }
    RECT client;
    if (DcRectToClient(hdc, *rect, *paint, &client)) {
        AccumulateHeaderItem(paint->drawn, client);
    }
}

// Dış DirectUI boyanırken status bar şeridindeki küçük tema çizimlerinin
// (görünüm düğmelerinin seçim kutusu) dikdörtgenini küçültür: kutu şeridin tam
// yüksekliğinde çizilir ve üst kenarı status bar çizgisiyle çakışır. Sınıf ya
// da parça filtrelenmez. Değişmeyecekse rect'in kendisi, küçültülecekse
// storage'a yazılan dikdörtgen döner (DC koordinatlarında).
const RECT* StatusButtonDrawRect(HDC hdc,
                                 const RECT* rect,
                                 RECT* storage) {
    if (!hdc || !rect || t_paintDepth <= 0) {
        return rect;
    }
    PaintFrame* paint = CurrentPaint(ContentKind::Outer);
    if (!paint || !paint->statusTop || g_unloading.load() ||
        !GetConfig()->settings.contentBox) {
        return rect;
    }
    RECT client;
    if (!DcRectToClient(hdc, *rect, *paint, &client)) {
        return rect;
    }
    std::optional<RECT> shrunk =
        StatusButtonRect(*rect, client, *paint->statusTop, paint->dpi);
    if (!shrunk) {
        return rect;
    }
    *storage = *shrunk;
    return storage;
}

using BeginPaint_t = decltype(&BeginPaint);
BeginPaint_t BeginPaint_Original;

HDC WINAPI BeginPaint_Hook(HWND hwnd, LPPAINTSTRUCT ps) {
    HDC hdc = BeginPaint_Original(hwnd, ps);
    if (!hdc || !ps || g_unloading.load()) {
        return hdc;
    }
    ContentKind kind = ContentKindOf(hwnd);
    if (kind != ContentKind::None && GetConfig()->settings.contentBox) {
        // Status bar'ın üst kenarı çerçeve eklenmeden hesaplanır (yığına
        // dokunmayan çağrılar).
        std::optional<int> statusTop;
        int dpi = 96;
        if (kind == ContentKind::Outer && IsLightTheme()) {
            RECT client;
            if (GetClientRect(hwnd, &client)) {
                statusTop =
                    StatusTopY(ReadOuterLayout(hwnd).childRects, client.bottom);
            }
            dpi = static_cast<int>(GetDpiForWindow(hwnd));
        }
        PaintFrame& frame = PushPaint(hwnd, kind, ps->rcPaint);
        frame.statusTop = statusTop;
        frame.dpi = dpi > 0 ? dpi : 96;
        return hdc;
    }
    if (kind == ContentKind::FileList) {
        return hdc;
    }
    // Bir boyamanın içinde başka bir pencere boyanıyor: yakalama yapmayan bir
    // çerçeve eklenir (EndPaint'te çıkarılır).
    SyncPaintStack();
    if (t_paintDepth > 0) {
        PushPaint(hwnd, ContentKind::None, ps->rcPaint);
    }
    return hdc;
}

using EndPaint_t = decltype(&EndPaint);
EndPaint_t EndPaint_Original;

BOOL WINAPI EndPaint_Hook(HWND hwnd, const PAINTSTRUCT* ps) {
    BOOL result = EndPaint_Original(hwnd, ps);
    if (g_unloading.load()) {
        return result;
    }
    PaintFrame frame;
    bool hasFrame = t_paintDepth > 0 && PopPaint(hwnd, &frame);
    ContentKind kind = hasFrame && frame.kind != ContentKind::None
                           ? frame.kind
                           : ContentKindOf(hwnd);
    if (kind == ContentKind::None) {
        return result;
    }
    if (!GetConfig()->settings.contentBox) {
        return result;
    }
    bool fileListFrame = hasFrame && frame.kind == ContentKind::FileList;
    DrawContentBox(hwnd, kind, fileListFrame ? &frame : nullptr);
    return result;
}

void HookContentBox() {
    {
        std::lock_guard<std::mutex> lock(g_contentBoxMutex);
        g_contentBoxes.clear();
    }
    g_paintGeneration.fetch_add(1);
    if (!WindhawkUtils::SetFunctionHook(BeginPaint, BeginPaint_Hook,
                                        &BeginPaint_Original) ||
        !WindhawkUtils::SetFunctionHook(EndPaint, EndPaint_Hook,
                                        &EndPaint_Original)) {
        Wh_Log(L"content box paint hooks unavailable");
    }
}

// Çizgi çizilmiş DirectUI pencerelerini yeniden boyatır (InvalidateRect
// thread'ler arası güvenlidir); tam yeniden boyama eski çizgileri sildiği için
// kayıtlar "çizilmedi" olarak işaretlenir.
void InvalidateContentBoxes() {
    std::vector<HWND> windows;
    {
        std::lock_guard<std::mutex> lock(g_contentBoxMutex);
        for (auto& [hwnd, state] : g_contentBoxes) {
            windows.push_back(hwnd);
            state.hasDrawn = false;
            state.hasGap = false;
        }
    }
    for (HWND hwnd : windows) {
        if (IsWindow(hwnd)) {
            InvalidateRect(hwnd, nullptr, FALSE);
        }
    }
}

using DrawThemeBackground_t = decltype(&DrawThemeBackground);
DrawThemeBackground_t DrawThemeBackground_Original;

HRESULT WINAPI DrawThemeBackground_Hook(HTHEME theme,
                                        HDC hdc,
                                        int partId,
                                        int stateId,
                                        LPCRECT rect,
                                        LPCRECT clipRect) {
    RECT shrunk;
    rect = StatusButtonDrawRect(hdc, rect, &shrunk);
    if (DrawSoftSelection(hdc, partId, stateId, rect, clipRect)) {
        return S_OK;
    }
    HRESULT hr = DrawThemeBackground_Original(theme, hdc, partId, stateId, rect,
                                              clipRect);
    if (SUCCEEDED(hr)) {
        DrawHeaderUnderline(theme, hdc, partId, rect, clipRect);
        CaptureHeaderItem(theme, hdc, partId, rect);
    }
    return hr;
}

using DrawThemeBackgroundEx_t = decltype(&DrawThemeBackgroundEx);
DrawThemeBackgroundEx_t DrawThemeBackgroundEx_Original;

HRESULT WINAPI DrawThemeBackgroundEx_Hook(HTHEME theme,
                                          HDC hdc,
                                          int partId,
                                          int stateId,
                                          LPCRECT rect,
                                          const DTBGOPTS* options) {
    const RECT* clipRect = nullptr;
    if (options && (options->dwFlags & DTBG_CLIPRECT)) {
        clipRect = &options->rcClip;
    }
    RECT shrunk;
    rect = StatusButtonDrawRect(hdc, rect, &shrunk);
    if (DrawSoftSelection(hdc, partId, stateId, rect, clipRect)) {
        return S_OK;
    }
    HRESULT hr = DrawThemeBackgroundEx_Original(theme, hdc, partId, stateId,
                                                rect, options);
    if (SUCCEEDED(hr)) {
        DrawHeaderUnderline(theme, hdc, partId, rect, clipRect);
        CaptureHeaderItem(theme, hdc, partId, rect);
    }
    return hr;
}

// Bir kanca kurulamazsa özellik o yol için kapalı kalır, mod çalışmaya devam
// eder.
void HookSoftSelection() {
    HMODULE module = GetModuleHandleW(L"uxtheme.dll");
    if (!module) {
        module = LoadLibraryExW(L"uxtheme.dll", nullptr,
                                LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    auto background = module ? reinterpret_cast<DrawThemeBackground_t>(
                                   GetProcAddress(module, "DrawThemeBackground"))
                             : nullptr;
    auto backgroundEx =
        module ? reinterpret_cast<DrawThemeBackgroundEx_t>(
                     GetProcAddress(module, "DrawThemeBackgroundEx"))
               : nullptr;
    bool ok = false;
    if (background &&
        WindhawkUtils::SetFunctionHook(background, DrawThemeBackground_Hook,
                                       &DrawThemeBackground_Original)) {
        ok = true;
    }
    if (backgroundEx &&
        WindhawkUtils::SetFunctionHook(backgroundEx,
                                       DrawThemeBackgroundEx_Hook,
                                       &DrawThemeBackgroundEx_Original)) {
        ok = true;
    }
    if (!ok) {
        Wh_Log(L"soft selection hook unavailable");
    }
}

// Bağlı nav ağaçlarını yeniden boyatır (InvalidateRect thread'ler arası
// güvenlidir); renk ayarı değişince ya da mod kapanınca hemen görünür.
void InvalidateNavTrees() {
    std::vector<HWND> trees;
    {
        std::lock_guard<std::mutex> lock(g_treesMutex);
        trees.assign(g_trees.begin(), g_trees.end());
    }
    for (HWND tree : trees) {
        if (IsWindow(tree)) {
            InvalidateRect(tree, nullptr, TRUE);
        }
    }
}

// Bu süreçteki Explorer pencerelerinin dosya listelerini (DirectUIHWND)
// yeniden boyatır (InvalidateRect thread'ler arası güvenlidir); sütun başlığı
// çizgisi ayarı değişince ya da mod kapanınca hemen görünür.
void InvalidateFileLists() {
    EnumWindows(
        [](HWND window, LPARAM) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(window, &pid);
            wchar_t name[64];
            if (pid != GetCurrentProcessId() ||
                !GetClassNameW(window, name, ARRAYSIZE(name)) ||
                wcscmp(name, L"CabinetWClass") != 0) {
                return TRUE;
            }
            EnumChildWindows(
                window,
                [](HWND child, LPARAM) -> BOOL {
                    wchar_t childName[64];
                    if (GetClassNameW(child, childName, ARRAYSIZE(childName)) &&
                        wcscmp(childName, L"DirectUIHWND") == 0) {
                        InvalidateRect(child, nullptr, TRUE);
                    }
                    return TRUE;
                },
                0);
            return TRUE;
        },
        0);
}

// ===== Mod lifecycle =====

std::vector<HWND> AttachedTrees() {
    std::lock_guard<std::mutex> lock(g_treesMutex);
    return {g_trees.begin(), g_trees.end()};
}

BOOL Wh_ModInit() {
    // Önceki bir kapatmada DLL sabitlendiyse (PinModule) bu aynı görüntüdür ve
    // globaller önceki oturumun son değerlerini taşır.
    g_unloading.store(false);
    g_lightThemeCheckedAt.store(0);

    g_runMsg = RegisterWindowMessageW(L"ExplorerTweaks_Run");
    PublishConfig(LoadSettings());
    if (!WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                        &CreateWindowExW_Original)) {
        Wh_Log(L"CreateWindowExW hook failed; only existing windows covered");
    }
    HookToolbar();
    HookDividers();
    HookHeaderThemes();
    HookSoftSelection();
    HookContentBox();
    return TRUE;
}

// Hook'lar Wh_ModInit'ten sonra uygulanır; mevcut pencereler burada taranırsa
// arada açılan bir pencere kaçmaz (iki kez bağlanması zararsızdır).
void Wh_ModAfterInit() {
    ForEachNavTree([](HWND tree) {
        RunOnWindowThread(tree, [tree] {
            AttachTree(tree);
            ApplyPinIcons(tree);
        });
    });
    // Mevcut pencereler ayraç rengi, vurgu ve çizgilerle yeniden boyanır.
    InvalidateNavTrees();
    InvalidateFileLists();
}

// Kancalar bundan sonra kaldırılır; o ana kadar hiçbir şey eklemezler ve
// davranışı değiştirmezler.
void Wh_ModBeforeUninit() {
    g_unloading.store(true);
}

// Kancalar kaldırıldıktan sonra, DLL boşaltılmadan önce çağrılır: ağaçları
// ayırır (pin ikonları geri gelir), toolbar'ı geri getirir ve pencereleri Windows'un kendi çizimiyle
// yeniden boyatır. Sonunda mod koduna işaret eden hiçbir subclass ya da kanca
// kalmamalıdır.
void Wh_ModUninit() {
    g_unloading.store(true);
    PublishConfig({.hideCommandBar = false,
                   .hidePins = false,
                   .subtleDividers = false,
                   .softSelection = false,
                   .headerUnderline = false,
                   .contentBox = false});
    InvalidateNavTrees();

    // Her ağaç kendi thread'inde ayrılır.
    for (HWND tree : AttachedTrees()) {
        RunOnWindowThread(tree, [tree] {
            // Yok edildiyse WM_NCDESTROY zaten ayırdı.
            if (GetTreeState(tree)) {
                DetachTree(tree);
            }
        });
        bool attached = false;
        {
            std::lock_guard<std::mutex> lock(g_treesMutex);
            attached = g_trees.count(tree) != 0;
        }
        if (attached && IsWindow(tree)) {
            Wh_Log(L"Uninit: tree %p could not be detached on its thread", tree);
            PinModule(L"Uninit: a nav tree subclass stays installed");
        }
    }

    // Toolbar geri gelir (yükseklik kancası kalktı).
    ApplyToolbars(false, true);
    {
        // Thread'ine ulaşılamayan pencerelerin XAML başvuruları başka bir
        // thread'de bırakılmaz (nadir, küçük sızıntı).
        std::lock_guard<std::mutex> lock(g_toolbarsMutex);
        if (!g_toolbars.empty()) {
            Wh_Log(L"Uninit: %zu toolbar(s) not restored", g_toolbars.size());
            new auto(std::move(g_toolbars));
            g_toolbars.clear();
        }
    }

    // BeginPaint/EndPaint kancaları kalktı; çizgi çizilmiş pencereler çizgisiz
    // yeniden boyanır.
    InvalidateFileLists();
    InvalidateContentBoxes();
    std::lock_guard<std::mutex> lock(g_contentBoxMutex);
    g_contentBoxes.clear();
}

void Wh_ModSettingsChanged() {
    PublishConfig(LoadSettings());

    // Liste kilit altında kopyalanır, kilit RunOnWindowThread'den önce bırakılır.
    for (HWND tree : AttachedTrees()) {
        RunOnWindowThread(tree, [tree] { ApplyPinIcons(tree); });
    }

    ApplyToolbars(GetConfig()->settings.hideCommandBar, false);

    // Tema bilgisi yeniden okunur ve pencereler yeniden boyanır.
    g_lightThemeCheckedAt.store(0);
    InvalidateNavTrees();
    InvalidateFileLists();
    InvalidateContentBoxes();
}

#endif  // ET_LOGIC_ONLY
