// ==WindhawkMod==
// @id              explorer-tweaks
// @name            Explorer Tweaks
// @description     Windows 11 File Explorer'ı sadeleştirir: tab satırı, toolbar, pin ikonları ve sol menü düzeni
// @version         1.0.0
// @author          omer
// @license         GPL-3.0
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -lole32 -loleaut32 -lshlwapi -lruntimeobject -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Tweaks

Windows 11 File Explorer'ı sadeleştiren, tek başına çalışan bir mod. Başka
modlara bağlı değildir.

## Özellikler

- **Tabları gizler.** Tab listesi ve "yeni sekme" düğmesi gizlenir; pencere
  düğmeleri ve sürükleme alanı için boş bir başlık şeridi kalır.
- **Toolbar'ı (command bar) gizler.**
- **Pin ikonlarını kaldırır.** Quick Access'teki pinli öğelerin yanındaki
  pin simgesi görünmez. Ayar kapatılınca ikonlar açık pencerelerde de hemen
  geri gelir.
- **Sol menüyü (navigation pane) düzenler:**
  - Sıralama: `navItems` listesindeki sıra menüdeki sırayı belirler.
  - Yeniden adlandırma: `newName` boş değilse öğe bu adla gösterilir.
  - Gizleme: `hidden: true` olan öğeler menüden kaldırılır.
  - Pinli klasörler en üste, en alta ya da Windows'un yerine konur.
  - Yatay ayraçlar sağdaki dikey ayraçla aynı renkte (#F7F7F7) çizilir
    (`subtleDividers`; yalnızca açık temada, koyu temada Windows'un rengi
    kalır).
  - Seçili/üzerine gelinen öğenin arka planı açık temada daha soluk,
    kenarlıksız, yuvarlak köşeli ve kenarlardan içeride çizilir
    (`softSelection`; koyu temada Windows'un çizimi kalır).
- **Sütun başlığının altına çizgi ekler.** Ayrıntılar görünümünde sütun
  başlıklarının altına, aralarındaki dikey çizgilerle aynı tipte (1 piksel,
  #E5E5E5) bir çizgi çizilir (`headerUnderline`; yalnızca açık temada). Mod
  etkinleştirilmeden önce açılmış pencerelerde görünmesi için pencereyi
  yeniden açmak gerekebilir.
- **Dosya listesi ve status bar çizgileri.** Status bar'ın üstüne tam
  genişlikte, dosya listesinin sağına son sütun hizasında aynı tipte ince
  çizgiler çizilir (`contentBox`; yalnızca açık temada).

## Ayarlar

`match` büyük/küçük harf duyarsız tam ad ya da `{CLSID}` olabilir. Listede
olmayan öğeler listedekilerden sonra, kendi sıralarıyla gelir.

Varsayılan ayardaki Phone CLSID'si (`{3611C374-...}`) kullanıcılar ve cihazlar
arasında farklı olabilir. Kendi CLSID'nizi şu kayıt defteri anahtarının altında
arayın:
`HKCU\Software\Microsoft\Windows\CurrentVersion\Explorer\Desktop\NameSpace`
Telefon öğesi Phone Link'in (CrossDevice) kök girdisidir: varsayılan değeri
`CrossDevice` ile başlayan alt anahtarın adı sizin CLSID'nizdir. Telefonun
görünen adı ise `HKCU\Software\Classes\CLSID\{o CLSID}` anahtarının varsayılan
değerindedir. Telefon eşleşmiyorsa o satırdaki `match` değerini kendi
CLSID'nizle değiştirin (ya da öğenin görünen adını yazın).

## Bilinen kısıtlar

- Gizleme (`hidden`) kayıt defteri üzerinden yapılır; yeni açılan pencerelerde
  görünür. Gerekirse Explorer'ı yeniden açın.
- Tab satırı gizlenir ama sekmeler kapatılmaz: Ctrl+T hâlâ (görünmez) sekme
  oluşturur.
- Mod kapatılınca açık pencerelerde sol menünün eski sırası yenileyince
  (F5) ya da pencereyi yeniden açınca geri gelir.
- Tab ve toolbar gizleme yalnızca WinUI 3 tabanlı yeni Explorer sürümlerinde
  çalışır.
- Çözülemeyen CLSID kuralları (örneğin telefon bağlı değilken) otomatik olarak
  yeniden denenir.
- Windows'un kendi davranışı (mod kaynaklı değil): bazı sistemlerde bir
  klasörün pini kaldırıldıktan sonra sol menüde Windows'un kendisi bir "Home"
  öğesi gösterir ve yeni pinlenen bir klasör, Explorer yeniden başlatılana
  kadar açık pencerelerde görünmeyebilir. Bu durum mod kapalıyken de olur.
- Kapsam dışı: Aç/Kaydet gibi başka uygulamaların pencereleri, sol menüye yeni
  öğe eklemek, pinli öğelerin kendi aralarındaki sırası, Windows 10.

Lisans: GPL-3.0.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hideTabs: true
  $name: Tabları gizle
- hideCommandBar: true
  $name: Toolbar'ı gizle
- hidePins: true
  $name: Quick Access pin ikonlarını kaldır
- pinnedPosition: bottom
  $name: Pinli klasörlerin yeri
  $options:
  - default: Windows varsayılanı
  - top: En üstte
  - bottom: En altta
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
- navItems:
  - - match: "This PC"
    - newName: ""
    - hidden: false
  - - match: "{3611C374-393E-41F8-98EB-1AD7BF051346}"
    - newName: "Phone"
    - hidden: false
  - - match: "Linux"
    - newName: ""
    - hidden: false
  $name: Sol menü öğeleri
  $description: Listedeki sıra menüdeki sırayı belirler. match görünen isim ya da {CLSID} olabilir.
*/
// ==/WindhawkModSettings==

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <algorithm>
#include <climits>
#include <cwchar>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// ===== Logic =====
// Windhawk'tan bağımsız saf mantık. ET_LOGIC_ONLY tanımlıyken tek başına
// derlenir (tests/logic_test.cpp), bu yüzden Windhawk başlığı gerektirmez.

struct NavRule {
    std::wstring match;
    std::wstring newName;
    bool hidden = false;
};

enum class PinnedPosition { Default, Top, Bottom };

struct NavEntry {
    std::wstring name;
    bool pinned;
};

// Büyük/küçük harf duyarsız karşılaştırma.
inline bool NamesEqual(std::wstring_view a, std::wstring_view b) {
    return CompareStringOrdinal(a.data(), static_cast<int>(a.size()),
                                b.data(), static_cast<int>(b.size()),
                                TRUE) == CSTR_EQUAL;
}

// "{" ile başlayıp "}" ile biten 38 karakterlik metin.
inline bool IsClsidString(std::wstring_view s) {
    return s.size() == 38 && s.front() == L'{' && s.back() == L'}';
}

// İsimle eşleşen ilk kuralın indeksi, yoksa -1. effectiveMatch[i] kural i'nin
// eşleşme metnidir; boş olanlar (çözülemeyen CLSID, boş match) hiçbir isimle
// eşleşmez.
inline int FindRule(const std::vector<NavRule>& rules,
                    const std::vector<std::wstring>& effectiveMatch,
                    std::wstring_view name) {
    size_t count = std::min(rules.size(), effectiveMatch.size());
    for (size_t i = 0; i < count; i++) {
        if (!effectiveMatch[i].empty() && NamesEqual(effectiveMatch[i], name)) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Çözülememiş (eşleşme metni boş) bir CLSID kuralı var mı?
inline bool HasUnresolvedClsid(const std::vector<NavRule>& rules,
                               const std::vector<std::wstring>& effectiveMatch) {
    for (size_t i = 0; i < rules.size(); i++) {
        if (IsClsidString(rules[i].match) &&
            (i >= effectiveMatch.size() || effectiveMatch[i].empty())) {
            return true;
        }
    }
    return false;
}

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

// Orijinal adı original olan öğenin yeni adı; yeniden adlandırılmıyorsa boş.
// Dönen görünüm rules'un ömrüne bağlıdır.
inline std::wstring_view NewNameFor(const std::vector<NavRule>& rules,
                                    const std::vector<std::wstring>& effectiveMatch,
                                    std::wstring_view original) {
    int i = FindRule(rules, effectiveMatch, original);
    return i == -1 ? std::wstring_view() : std::wstring_view(rules[i].newName);
}

// Orijinal adı original olan öğede gösterilmesi gereken metin.
inline std::wstring_view DisplayNameFor(
    const std::vector<NavRule>& rules,
    const std::vector<std::wstring>& effectiveMatch,
    std::wstring_view original) {
    std::wstring_view newName = NewNameFor(rules, effectiveMatch, original);
    return newName.empty() ? original : newName;
}

struct NameUpdate {
    std::wstring original;  // öğenin bu mesajdan sonraki orijinal adı
    std::wstring display;   // ağaca yazılacak metin
};

// Bir öğeye (ekleme ya da güncelleme ile) gelen metni yorumlar. recorded,
// öğe için daha önce kaydedilmiş orijinal addır (yoksa nullptr). Gelen metin
// zaten bizim gösterdiğimiz yeni adsa (Explorer metni okuyup geri yazmış)
// orijinal korunur; aksi halde gelen metin yeni orijinaldir. Eşleştirme hiçbir
// zaman yeni ad üzerinden yapılmaz.
inline NameUpdate ResolveIncomingText(
    const std::vector<NavRule>& rules,
    const std::vector<std::wstring>& effectiveMatch,
    const std::wstring* recorded,
    std::wstring_view incoming) {
    if (recorded) {
        std::wstring_view current = NewNameFor(rules, effectiveMatch, *recorded);
        if (!current.empty() && current == incoming) {
            return {*recorded, std::wstring(incoming)};
        }
    }
    return {std::wstring(incoming),
            std::wstring(DisplayNameFor(rules, effectiveMatch, incoming))};
}

// entries için yeni sırayı orijinal indeksler cinsinden döner.
inline std::vector<int> ComputeOrder(
    const std::vector<NavEntry>& entries,
    const std::vector<NavRule>& rules,
    const std::vector<std::wstring>& effectiveMatch,
    PinnedPosition pos) {
    std::vector<int> pinned;
    std::vector<std::pair<int, int>> keyed;  // (kural indeksi, orijinal indeks)
    for (size_t i = 0; i < entries.size(); i++) {
        if (entries[i].pinned) {
            pinned.push_back(static_cast<int>(i));
        } else {
            int rule = FindRule(rules, effectiveMatch, entries[i].name);
            keyed.emplace_back(rule == -1 ? INT_MAX : rule,
                               static_cast<int>(i));
        }
    }
    std::stable_sort(keyed.begin(), keyed.end());

    std::vector<int> sorted;
    sorted.reserve(keyed.size());
    for (const auto& k : keyed) {
        sorted.push_back(k.second);
    }

    std::vector<int> result;
    result.reserve(entries.size());
    switch (pos) {
        case PinnedPosition::Bottom:
            result = sorted;
            result.insert(result.end(), pinned.begin(), pinned.end());
            break;
        case PinnedPosition::Top:
            result = pinned;
            result.insert(result.end(), sorted.begin(), sorted.end());
            break;
        case PinnedPosition::Default: {
            size_t next = 0;
            for (size_t i = 0; i < entries.size(); i++) {
                result.push_back(entries[i].pinned ? static_cast<int>(i)
                                                   : sorted[next++]);
            }
            break;
        }
    }
    return result;
}

// Fazladan öğe kararında kullanılan kök çocuğu.
struct RootItem {
    std::wstring name;  // orijinal ad
    bool pinned = false;
    bool busy = false;  // seçili ya da yüklenmiş çocukları var
};

// Kabuk yenilemesinden sonra Explorer, yeniden sıralanmış ağaca This PC'yi
// ikinci kez ya da gizli Home'u ekleyebilir. Kaldırılacak öğelerin
// indekslerini döner: This PC'nin fazla kopyaları (sondan başlayarak, en az
// biri kalır) ve homeUnexpected ise Home. Pinli ya da kullanımdaki (busy)
// öğelere dokunulmaz; boş ad hiçbir şeyle eşleşmez.
inline std::vector<int> FindExtraItems(const std::vector<RootItem>& items,
                                       std::wstring_view thisPcName,
                                       std::wstring_view homeName,
                                       bool homeUnexpected) {
    auto is = [](const RootItem& item, std::wstring_view name) {
        return !item.pinned && !name.empty() && NamesEqual(item.name, name);
    };
    int copies = 0;
    for (const RootItem& item : items) {
        copies += is(item, thisPcName);
    }
    std::vector<int> extra;
    for (int i = static_cast<int>(items.size()) - 1; i >= 0; i--) {
        if (items[i].busy) {
            continue;
        }
        if (copies > 1 && is(items[i], thisPcName)) {
            copies--;
            extra.push_back(i);
        } else if (homeUnexpected && is(items[i], homeName)) {
            extra.push_back(i);
        }
    }
    return extra;
}

// Ağacın ilk görünür öğesi (TVGN_FIRSTVISIBLE): yok, gizli kök, kökün bir
// çocuğu (index: o çocuğun sıralamadan önceki indeksi) ya da daha derin bir öğe.
enum class TopItemKind { None, Root, RootChild, Other };

struct TopItem {
    TopItemKind kind = TopItemKind::None;
    int index = -1;
};

// Kökün çocukları order'a (ComputeOrder sonucu: yeni konum → eski indeks) göre
// sıralandıktan sonra ilk görünür yapılacak öğe. comctl32 sıralamada ilk
// görünür öğeyi güncellemez; sıralamadan önceki ilk çocuk yerinde kalır ve
// ağaç gezinene kadar boş çizilir. Görünüm en üstteyse (eski ilk çocuk ya da
// hiç öğe yok) yeni ilk çocuk, kök en üstteyse kök, kaydırılmışsa aynı öğe
// (comctl32 konumunu yeniden hesaplasın diye yeniden kurulur) döner. Geçersiz
// girdide None: çağıran ilk görünür öğeye dokunmaz.
inline TopItem FirstVisibleAfterSort(const std::vector<int>& order,
                                     TopItem before) {
    switch (before.kind) {
        case TopItemKind::Root:
        case TopItemKind::Other:
            return before;
        case TopItemKind::None:
            if (order.empty()) {
                return {};
            }
            return {TopItemKind::RootChild, order[0]};
        case TopItemKind::RootChild:
            if (before.index < 0 ||
                static_cast<size_t>(before.index) >= order.size()) {
                return {};
            }
            if (before.index == 0) {
                return {TopItemKind::RootChild, order[0]};
            }
            return before;
    }
    return {};
}

// Sıralamadan sonra ertelenmiş görünüm onarımı gerekli mi? comctl32'nin
// görünüm durumu bayatladıysa ağacın ilk görünür öğesi (hasTop) gizli kök ya da
// kökün ilk çocuğu (topIsAnchor) değildir, oysa kaydırma yoktur. Kullanıcı
// kaydırdıysa (scrolled) ya da ilk görünür öğe yoksa dokunulmaz.
inline bool NeedsViewFix(bool scrolled, bool hasTop, bool topIsAnchor) {
    return !scrolled && hasTop && !topIsAnchor;
}

// ----- XAML island yüksekliği -----

// Island yüksekliği toolbar'sız değere ölçeklensin mi? Toolbar gerçekten
// gizlendiyse (collapsed) ya da gizlenmesi bekleniyorsa (expected: XAML henüz
// kurulmadı ve başarısız da olmadı). Beklenti baştan hesaba katılmazsa pencere
// yüksek açılıp görünürken küçülür; DWM cam bölgesi eski yükseklikte kalır ve o
// şeritteki GDI yazıları şeffaf (silik) çizilir.
inline bool ShouldScaleIsland(bool hideCommandBar, bool collapsed,
                              bool expected) {
    return hideCommandBar && (collapsed || expected);
}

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

// ----- Gizleme: yedek listesi ve yedek değeri -----

// CLSID metninin ASCII büyük harfli hali. Windhawk storage anahtarları ve
// yedek listesi hep bu biçimi kullanır, böylece büyük/küçük harf farkı aynı
// CLSID'yi iki kayda bölmez.
inline std::wstring NormalizeClsid(std::wstring_view s) {
    std::wstring result(s);
    for (wchar_t& c : result) {
        if (c >= L'a' && c <= L'z') {
            c = static_cast<wchar_t>(c - L'a' + L'A');
        }
    }
    return result;
}

inline bool ContainsClsid(const std::vector<std::wstring>& list,
                          std::wstring_view clsid) {
    for (const std::wstring& item : list) {
        if (NamesEqual(item, clsid)) {
            return true;
        }
    }
    return false;
}

// clsid CLSID biçimindeyse ve listede yoksa sona (normalleştirilmiş) ekler.
inline bool AddToBackupList(std::vector<std::wstring>& list,
                            std::wstring_view clsid) {
    if (!IsClsidString(clsid) || ContainsClsid(list, clsid)) {
        return false;
    }
    list.push_back(NormalizeClsid(clsid));
    return true;
}

inline bool RemoveFromBackupList(std::vector<std::wstring>& list,
                                 std::wstring_view clsid) {
    for (auto it = list.begin(); it != list.end(); ++it) {
        if (NamesEqual(*it, clsid)) {
            list.erase(it);
            return true;
        }
    }
    return false;
}

// ";" ile ayrılmış CLSID'ler. CLSID olmayan ve boş parçalar atılır; tekrarlar
// (büyük/küçük harf duyarsız) tek kayda iner, ilk görülme sırası korunur.
inline std::vector<std::wstring> ParseBackupList(std::wstring_view text) {
    std::vector<std::wstring> list;
    size_t pos = 0;
    while (pos <= text.size()) {
        size_t end = text.find(L';', pos);
        if (end == std::wstring_view::npos) {
            end = text.size();
        }
        AddToBackupList(list, text.substr(pos, end - pos));
        pos = end + 1;
    }
    return list;
}

inline std::wstring SerializeBackupList(const std::vector<std::wstring>& list) {
    std::wstring text;
    for (const std::wstring& item : list) {
        if (!text.empty()) {
            text += L';';
        }
        text += item;
    }
    return text;
}

// Gizlemeden önceki System.IsPinnedToNameSpaceTree değeri: değer hiç yoktu
// (absent) ya da bir DWORD'du.
struct BackupValue {
    bool absent = true;
    DWORD value = 0;
};

inline std::wstring SerializeBackupValue(const BackupValue& v) {
    return v.absent ? std::wstring(L"absent") : std::to_wstring(v.value);
}

// "absent" ya da işaretsiz ondalık DWORD (boşluk, işaret, önek yok).
inline bool ParseBackupValue(std::wstring_view text, BackupValue& out) {
    if (text == L"absent") {
        out = {true, 0};
        return true;
    }
    if (text.empty() || text.size() > 10) {
        return false;
    }
    unsigned long long n = 0;
    for (wchar_t c : text) {
        if (c < L'0' || c > L'9') {
            return false;
        }
        n = n * 10 + static_cast<unsigned long long>(c - L'0');
    }
    if (n > 0xFFFFFFFFull) {
        return false;
    }
    out = {false, static_cast<DWORD>(n)};
    return true;
}

struct HiddenPlan {
    std::vector<std::wstring> hide;     // hedefte, yedeği yok: yedekle + gizle
    std::vector<std::wstring> ensure;   // hedefte, yedeği var: gizli olduğunu doğrula
    std::vector<std::wstring> restore;  // yedeği var, hedefte değil: geri yükle
};

// target: gizlenmesi istenen CLSID'ler; backups: yedek listesi. anyUnresolved:
// çözülemeyen bir gizli kural var. Böyle bir kuralın CLSID'i hedefte yoktur ve
// yedeği geri yüklenmeye aday görünür; bu yüzden o turda hiçbir şey geri
// yüklenmez (gizleme ve doğrulama sürer).
inline HiddenPlan PlanHidden(const std::vector<std::wstring>& target,
                             const std::vector<std::wstring>& backups,
                             bool anyUnresolved = false) {
    HiddenPlan plan;
    for (const std::wstring& clsid : target) {
        (ContainsClsid(backups, clsid) ? plan.ensure : plan.hide)
            .push_back(clsid);
    }
    for (const std::wstring& clsid : backups) {
        if (!anyUnresolved && !ContainsClsid(target, clsid)) {
            plan.restore.push_back(clsid);
        }
    }
    return plan;
}

// hidden: true olan kuralların CLSID'leri (normalleştirilmiş, tekilleştirilmiş,
// kural sırasıyla). CLSID kuralları doğrudan, isim kuralları resolveName ile
// (std::wstring(std::wstring_view); çözülemezse boş ya da CLSID olmayan döner)
// CLSID'e çevrilir; çözülemeyenler atlanır ve *unresolved (verilmişse) true
// olur, aksi halde false. Boş match'li ve gizli olmayan kurallar sayılmaz.
template <typename ResolveName>
std::vector<std::wstring> ComputeHiddenTargets(
    const std::vector<NavRule>& rules,
    ResolveName&& resolveName,
    bool* unresolved = nullptr) {
    if (unresolved) {
        *unresolved = false;
    }
    std::vector<std::wstring> targets;
    for (const NavRule& rule : rules) {
        if (!rule.hidden || rule.match.empty()) {
            continue;
        }
        std::wstring clsid = IsClsidString(rule.match)
                                 ? rule.match
                                 : std::wstring(resolveName(rule.match));
        if (!IsClsidString(clsid)) {
            if (unresolved) {
                *unresolved = true;
            }
            continue;
        }
        AddToBackupList(targets, clsid);
    }
    return targets;
}

// ----- XAML: thread kayıtları ve diagnostics referanslarının bırakılması -----

// Bir XAML UI thread'i için tutulan kayıt artık sahipsiz mi? opened: thread id
// ile açılabildi; stillActive: çıkış kodu STILL_ACTIVE; created: o id'deki
// thread'in oluşturulma zamanı; recorded: kayıttaki zaman (farklıysa id başka
// bir thread'e geçmiştir).
inline bool IsThreadRecordStale(bool opened,
                                bool stillActive,
                                unsigned long long created,
                                unsigned long long recorded) {
    return !opened || !stillActive || created != recorded;
}

// Sıralar ve tekrarları atar (bir üst eleman her çocuğu için bir kez kuyruğa
// girer).
template <typename T>
void SortUnique(std::vector<T>& values) {
    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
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
#include <ocidl.h>
#include <uxtheme.h>
#include <shlobj.h>
#include <unknwn.h>
#include <xamlom.h>
#define STRSAFE_NO_DEPRECATE
#include <strsafe.h>
#include <windhawk_utils.h>

// windows.h'deki GetCurrentTime makrosu C++/WinRT XAML başlıklarıyla çakışır.
#undef GetCurrentTime
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.h>
#include <winrt/Microsoft.UI.Content.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Data.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>

#include <atomic>
#include <cmath>
#include <cstring>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <unordered_map>
#include <unordered_set>

// Wh_ModBeforeUninit'te true olur. Bundan sonra kancalar hiçbir şey eklemez ve
// davranışı değiştirmez (doğrudan orijinale geçer), yeni XAML işi başlamaz.
std::atomic<bool> g_unloading{false};

// Boşaltmadan sonra mod koduna hâlâ ulaşılabilecekse (bitmeyen yardımcı
// thread, süren XAML geri çağrısı, ulaşılamayan XAML thread'i, kendi
// thread'inde ayrılamayan ağaç) DLL süreç ömrü boyunca yüklü tutulur: Windhawk
// modu kapatır ama kod bellekten kalkmaz, geride kalan geri çağrılar çökmeye
// yol açmaz. Mod yeniden açılırsa aynı görüntü yüklenir; bu yüzden süreç
// başına durum Wh_ModInit'te sıfırlanır.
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
    bool hideTabs = true;
    bool hideCommandBar = true;
    bool hidePins = true;
    PinnedPosition pinnedPosition = PinnedPosition::Bottom;
    bool subtleDividers = true;
    bool softSelection = true;
    bool headerUnderline = true;
    bool contentBox = true;
    std::vector<NavRule> navItems;
};

// Ayarların değişmez anlık görüntüsü. Wh_ModSettingsChanged Explorer'ın UI
// thread'lerinden farklı bir thread'de çalışır; okuyucular GetConfig() ile
// kendi kopyalarını alır, yazıcı yeni bir Config kurup işaretçiyi değiştirir.
struct Config {
    Settings settings;
    // effectiveMatch[i]: navItems[i]'nin eşleşme metni. CLSID kuralları için
    // çözülen görünen ad; çözülemezse boş.
    std::vector<std::wstring> effectiveMatch;
    // This PC ve Home'un görünen adları (bkz. RemoveExtraItems).
    std::wstring thisPcName;
    std::wstring homeName;
};

std::mutex g_configMutex;
std::shared_ptr<const Config> g_config = std::make_shared<const Config>();

std::shared_ptr<const Config> GetConfig() {
    std::lock_guard<std::mutex> lock(g_configMutex);
    return g_config;
}

static std::wstring ReadStringSetting(const wchar_t* fmt, int index) {
    PCWSTR value = Wh_GetStringSetting(fmt, index);
    std::wstring result = value ? value : L"";
    Wh_FreeStringSetting(value);
    return result;
}

Settings LoadSettings() {
    Settings s;
    s.hideTabs = Wh_GetIntSetting(L"hideTabs") != 0;
    s.hideCommandBar = Wh_GetIntSetting(L"hideCommandBar") != 0;
    s.hidePins = Wh_GetIntSetting(L"hidePins") != 0;
    s.subtleDividers = Wh_GetIntSetting(L"subtleDividers") != 0;
    s.softSelection = Wh_GetIntSetting(L"softSelection") != 0;
    s.headerUnderline = Wh_GetIntSetting(L"headerUnderline") != 0;
    s.contentBox = Wh_GetIntSetting(L"contentBox") != 0;

    PCWSTR pos = Wh_GetStringSetting(L"pinnedPosition");
    if (pos && wcscmp(pos, L"top") == 0) {
        s.pinnedPosition = PinnedPosition::Top;
    } else if (pos && wcscmp(pos, L"default") == 0) {
        s.pinnedPosition = PinnedPosition::Default;
    } else {
        s.pinnedPosition = PinnedPosition::Bottom;
    }
    Wh_FreeStringSetting(pos);

    // Liste, match ve newName ikisi birden boş olan ilk indekste biter.
    for (int i = 0;; i++) {
        NavRule rule;
        rule.match = ReadStringSetting(L"navItems[%d].match", i);
        rule.newName = ReadStringSetting(L"navItems[%d].newName", i);
        if (rule.match.empty() && rule.newName.empty()) {
            break;
        }
        rule.hidden = Wh_GetIntSetting(L"navItems[%d].hidden", i) != 0;
        s.navItems.push_back(std::move(rule));
    }

    return s;
}

// "shell:::{CLSID}" öğesinin o anki görünen adı. COM başlatılmış bir thread'de
// çağrılmalıdır. Hata olursa boş döner.
constexpr wchar_t kThisPcClsid[] = L"{20D04FE0-3AEA-1069-A2D8-08002B30309D}";
constexpr wchar_t kHomeClsid[] = L"{F874310E-B6B7-47DC-BC84-B9E6B38F5903}";

std::wstring ResolveClsidDisplayName(std::wstring_view clsid) {
    std::wstring path = L"shell:::";
    path.append(clsid);

    PIDLIST_ABSOLUTE pidl = nullptr;
    HRESULT hr = SHParseDisplayName(path.c_str(), nullptr, &pidl, 0, nullptr);
    if (FAILED(hr) || !pidl) {
        Wh_Log(L"ResolveClsidDisplayName: SHParseDisplayName(%s) failed "
               L"(0x%08X)",
               path.c_str(), static_cast<unsigned>(hr));
        return L"";
    }

    PWSTR name = nullptr;
    hr = SHGetNameFromIDList(pidl, SIGDN_NORMALDISPLAY, &name);
    CoTaskMemFree(pidl);
    if (FAILED(hr) || !name) {
        Wh_Log(L"ResolveClsidDisplayName: SHGetNameFromIDList(%s) failed "
               L"(0x%08X)",
               path.c_str(), static_cast<unsigned>(hr));
        CoTaskMemFree(name);
        return L"";
    }

    std::wstring result = name;
    CoTaskMemFree(name);
    return result;
}

// Her kuralın eşleşme metnini çözer. İsim kuralları olduğu gibi kullanılır;
// CLSID kuralları görünen adlarına çözülür (çözülemezse boş kalır ve hiçbir
// öğeyle eşleşmez).
std::vector<std::wstring> ResolveRules(const Settings& s) {
    std::vector<std::wstring> effective;
    effective.reserve(s.navItems.size());
    for (const NavRule& rule : s.navItems) {
        effective.push_back(IsClsidString(rule.match)
                                ? ResolveClsidDisplayName(rule.match)
                                : rule.match);
    }
    return effective;
}

// Bulunulan thread'de COM'u kapsam boyunca başlatır. Thread zaten başka bir
// modda başlatılmışsa (RPC_E_CHANGED_MODE) dokunmaz.
struct ComScope {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    ComScope() = default;
    ~ComScope() {
        if (SUCCEEDED(hr)) {  // S_OK ya da S_FALSE
            CoUninitialize();
        }
    }
    ComScope(const ComScope&) = delete;
    ComScope& operator=(const ComScope&) = delete;
};

// Son CLSID çözüm denemesinin zamanı (GetTickCount64), süreç genelinde.
// Çözülemeyen CLSID kurallarının yeniden denenmesini kısar.
constexpr unsigned long long kResolveRetryMs = 5000;
std::atomic<unsigned long long> g_lastResolveAttempt{0};

// Ayarları okur, kuralları çözer ve yeni Config'i yayınlar. Yalnızca
// Wh_ModInit ve Wh_ModSettingsChanged thread'lerinden çağrılır; CLSID çözümü
// için COM burada başlatılır.
void ReloadConfig() {
    ComScope com;
    g_lastResolveAttempt.store(GetTickCount64());
    auto config = std::make_shared<Config>();
    config->settings = LoadSettings();
    config->effectiveMatch = ResolveRules(config->settings);
    config->thisPcName = ResolveClsidDisplayName(kThisPcClsid);
    config->homeName = ResolveClsidDisplayName(kHomeClsid);

    std::shared_ptr<const Config> old;
    {
        std::lock_guard<std::mutex> lock(g_configMutex);
        old = std::exchange(g_config, std::move(config));
    }
    // Eski Config (son okuyucu bırakmadıysa) kilidin dışında serbest kalır.
}

// ===== Hiding =====
// Gizleme, HKCU\Software\Classes\CLSID\{...} altındaki
// System.IsPinnedToNameSpaceTree = 0 değeriyle yapılır (HKLM'ye dokunulmaz).
// Orijinal değer, registry'ye yazmadan ÖNCE Windhawk storage'ına "backup/{CLSID}"
// olarak yedeklenir; böylece araya giren bir çökme orijinal değeri kaybettirmez.
// Storage numaralandırma sunmadığı için yedeği olan CLSID'ler "backupList"
// değerinde ";" ile ayrılmış tutulur.

constexpr wchar_t kPinnedValueName[] = L"System.IsPinnedToNameSpaceTree";
constexpr wchar_t kBackupListName[] = L"backupList";
// ~200 CLSID. Wh_GetStringValue sığmayan değerde boş döner; bu sınır pratikte
// aşılmaz (kullanıcı birkaç öğe gizler).
constexpr size_t kBackupListChars = 8192;
constexpr size_t kBackupValueChars = 64;

// Durum (storage + registry) aynı anda yalnızca bir yerde değişir. Windhawk
// storage'ı ve HKCU, modun yüklü olduğu tüm explorer.exe süreçlerince
// paylaşılır ve Wh_ModSettingsChanged hepsinde çalışır; bu yüzden plan +
// uygulama + geri yükleme oturum genelinde adlı bir mutex altında yapılır.
// Mutex oluşturulamazsa süreç içi kilide düşülür.
constexpr wchar_t kHiddenMutexName[] = L"Local\\ExplorerTweaks_Hidden";
constexpr DWORD kHiddenLockTimeoutMs = 10000;
HANDLE g_hiddenMutex = nullptr;
std::mutex g_hiddenLocalMutex;

class HiddenLock {
   public:
    HiddenLock() {
        if (!g_hiddenMutex) {
            m_local = std::unique_lock<std::mutex>(g_hiddenLocalMutex);
            m_acquired = true;
            return;
        }
        DWORD wait = WaitForSingleObject(g_hiddenMutex, kHiddenLockTimeoutMs);
        // Sahibi kilidi bırakmadan çıktıysa (WAIT_ABANDONED) kilit yine bize
        // geçer; yarım kalan işlem idempotent adımlarla yeniden yapılır.
        m_owned = wait == WAIT_OBJECT_0 || wait == WAIT_ABANDONED;
        m_acquired = m_owned;
        if (wait == WAIT_ABANDONED) {
            Wh_Log(L"HiddenLock: previous owner exited while holding the lock");
        } else if (!m_owned) {
            Wh_Log(L"HiddenLock: wait failed (%lu, %u); skipping",
                   static_cast<unsigned long>(wait), GetLastError());
        }
    }
    ~HiddenLock() {
        if (m_owned) {
            ReleaseMutex(g_hiddenMutex);
        }
    }
    HiddenLock(const HiddenLock&) = delete;
    HiddenLock& operator=(const HiddenLock&) = delete;

    bool Acquired() const { return m_acquired; }

   private:
    std::unique_lock<std::mutex> m_local;
    bool m_owned = false;
    bool m_acquired = false;
};

std::wstring ClsidKeyPath(std::wstring_view clsid) {
    std::wstring path = L"Software\\Classes\\CLSID\\";
    path.append(clsid);
    return path;
}

std::wstring BackupValueName(std::wstring_view clsid) {
    return L"backup/" + NormalizeClsid(clsid);
}

std::vector<std::wstring> LoadBackupList() {
    std::vector<wchar_t> buf(kBackupListChars);
    size_t n = Wh_GetStringValue(kBackupListName, buf.data(), buf.size());
    return ParseBackupList(std::wstring_view(buf.data(), n));
}

bool SaveBackupList(const std::vector<std::wstring>& list) {
    BOOL ok = list.empty()
                  ? Wh_DeleteValue(kBackupListName)
                  : Wh_SetStringValue(kBackupListName,
                                      SerializeBackupList(list).c_str());
    if (!ok) {
        Wh_Log(L"SaveBackupList: storage write failed");
    }
    return ok != FALSE;
}

// Değerin o anki durumu. Anahtar ya da değer yoksa absent. Okunamazsa ya da
// DWORD değilse false (neden loglanır); çağıran o CLSID'e dokunmaz.
bool ReadPinnedValue(std::wstring_view clsid, BackupValue& out) {
    std::wstring path = ClsidKeyPath(clsid);
    HKEY key = nullptr;
    LSTATUS rc = RegOpenKeyExW(HKEY_CURRENT_USER, path.c_str(), 0,
                               KEY_QUERY_VALUE, &key);
    if (rc == ERROR_FILE_NOT_FOUND || rc == ERROR_PATH_NOT_FOUND) {
        out = {true, 0};
        return true;
    }
    if (rc != ERROR_SUCCESS) {
        Wh_Log(L"ReadPinnedValue: RegOpenKeyEx(%s) failed (%ld)", path.c_str(),
               static_cast<long>(rc));
        return false;
    }
    DWORD type = 0;
    DWORD data = 0;
    DWORD size = sizeof(data);
    rc = RegQueryValueExW(key, kPinnedValueName, nullptr, &type,
                          reinterpret_cast<BYTE*>(&data), &size);
    RegCloseKey(key);
    if (rc == ERROR_FILE_NOT_FOUND) {
        out = {true, 0};
        return true;
    }
    if (rc != ERROR_SUCCESS) {
        Wh_Log(L"ReadPinnedValue: RegQueryValueEx(%s) failed (%ld)",
               path.c_str(), static_cast<long>(rc));
        return false;
    }
    if (type != REG_DWORD || size != sizeof(data)) {
        Wh_Log(L"ReadPinnedValue: %s has unexpected type %lu; leaving it alone",
               path.c_str(), static_cast<unsigned long>(type));
        return false;
    }
    out = {false, data};
    return true;
}

// Anahtar yoksa oluşturur.
bool WritePinnedValue(std::wstring_view clsid, DWORD value) {
    std::wstring path = ClsidKeyPath(clsid);
    HKEY key = nullptr;
    LSTATUS rc = RegCreateKeyExW(HKEY_CURRENT_USER, path.c_str(), 0, nullptr,
                                 0, KEY_SET_VALUE, nullptr, &key, nullptr);
    if (rc != ERROR_SUCCESS) {
        Wh_Log(L"WritePinnedValue: RegCreateKeyEx(%s) failed (%ld)",
               path.c_str(), static_cast<long>(rc));
        return false;
    }
    rc = RegSetValueExW(key, kPinnedValueName, 0, REG_DWORD,
                        reinterpret_cast<const BYTE*>(&value), sizeof(value));
    RegCloseKey(key);
    if (rc != ERROR_SUCCESS) {
        Wh_Log(L"WritePinnedValue: RegSetValueEx(%s) failed (%ld)",
               path.c_str(), static_cast<long>(rc));
        return false;
    }
    return true;
}

// Değeri siler; anahtara dokunmaz. Zaten yoksa başarılıdır.
bool DeletePinnedValue(std::wstring_view clsid) {
    std::wstring path = ClsidKeyPath(clsid);
    HKEY key = nullptr;
    LSTATUS rc = RegOpenKeyExW(HKEY_CURRENT_USER, path.c_str(), 0,
                               KEY_SET_VALUE, &key);
    if (rc == ERROR_FILE_NOT_FOUND || rc == ERROR_PATH_NOT_FOUND) {
        return true;
    }
    if (rc != ERROR_SUCCESS) {
        Wh_Log(L"DeletePinnedValue: RegOpenKeyEx(%s) failed (%ld)",
               path.c_str(), static_cast<long>(rc));
        return false;
    }
    rc = RegDeleteValueW(key, kPinnedValueName);
    RegCloseKey(key);
    if (rc != ERROR_SUCCESS && rc != ERROR_FILE_NOT_FOUND) {
        Wh_Log(L"DeletePinnedValue: RegDeleteValue(%s) failed (%ld)",
               path.c_str(), static_cast<long>(rc));
        return false;
    }
    return true;
}

void AppendNamespaceClsids(HKEY root, std::vector<std::wstring>& out) {
    HKEY key = nullptr;
    if (RegOpenKeyExW(root,
                      L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer"
                      L"\\Desktop\\NameSpace",
                      0, KEY_ENUMERATE_SUB_KEYS, &key) != ERROR_SUCCESS) {
        return;
    }
    for (DWORD i = 0;; i++) {
        wchar_t name[64];
        DWORD len = ARRAYSIZE(name);
        LSTATUS rc = RegEnumKeyExW(key, i, name, &len, nullptr, nullptr,
                                   nullptr, nullptr);
        if (rc == ERROR_NO_MORE_ITEMS) {
            break;
        }
        if (rc == ERROR_MORE_DATA) {
            continue;  // CLSID olamayacak kadar uzun
        }
        if (rc != ERROR_SUCCESS) {
            Wh_Log(L"AppendNamespaceClsids: RegEnumKeyEx failed (%ld)",
                   static_cast<long>(rc));
            break;
        }
        AddToBackupList(out, name);  // CLSID olmayanları atar, tekilleştirir
    }
    RegCloseKey(key);
}

// Görünen adı name olan nav pane CLSID'i; bulunamazsa boş. Adaylar: bilinen
// sabitler ile HKLM/HKCU Desktop\NameSpace alt anahtarları. COM başlatılmış
// bir thread'de çağrılmalıdır.
std::wstring FindClsidByName(std::wstring_view name) {
    std::vector<std::wstring> candidates;
    for (const wchar_t* known : {
             L"{20D04FE0-3AEA-1069-A2D8-08002B30309D}",  // This PC
             L"{F02C1A0D-BE21-4350-88B0-7367FC96EF3C}",  // Network
             L"{f874310e-b6b7-47dc-bc84-b9e6b38f5903}",  // Home
             L"{e88865ea-0e1c-4e20-9aa6-edcd0212c87c}",  // Gallery
         }) {
        AddToBackupList(candidates, known);
    }
    AppendNamespaceClsids(HKEY_LOCAL_MACHINE, candidates);
    AppendNamespaceClsids(HKEY_CURRENT_USER, candidates);

    for (const std::wstring& clsid : candidates) {
        std::wstring resolved = ResolveClsidDisplayName(clsid);
        if (!resolved.empty() && NamesEqual(resolved, name)) {
            return clsid;
        }
    }
    Wh_Log(L"FindClsidByName: no nav item named \"%.*s\"",
           static_cast<int>(name.size()), name.data());
    return L"";
}

bool EnsureHidden(const std::wstring& clsid);

// Storage'daki yedek değeri; yoksa ya da çözümlenemiyorsa false.
bool ReadBackupValue(std::wstring_view clsid, BackupValue& out) {
    std::wstring name = BackupValueName(clsid);
    wchar_t buf[kBackupValueChars];
    size_t n = Wh_GetStringValue(name.c_str(), buf, ARRAYSIZE(buf));
    return n != 0 && ParseBackupValue(std::wstring_view(buf, n), out);
}

// clsid'i yedekleyip gizler. Sıra: (1) mevcut değeri oku, (2) yedek değerini
// yaz, (3) yedek listesine ekle, (4) registry'ye 0 yaz. Registry yazımı
// başarısız olursa 2-3 geri alınır; böylece yedeği olmayan bir CLSID'in
// "gizlenmiş" sayılması ya da başarısız yazım için yedek kalması olmaz.
// Geçerli bir yedek zaten varsa (başka bir süreç ya da yarım kalmış bir tur
// yazmış) asla üzerine yazılmaz: o anki registry değeri zaten bizim 0'ımız
// olabilir. Yalnızca listede olduğu ve gizli olduğu sağlanır.
bool HideOne(const std::wstring& clsid) {
    BackupValue existing;
    if (ReadBackupValue(clsid, existing)) {
        Wh_Log(L"HideOne: %s already has a backup (%s); keeping it",
               clsid.c_str(), SerializeBackupValue(existing).c_str());
        std::vector<std::wstring> list = LoadBackupList();
        if (AddToBackupList(list, clsid) && !SaveBackupList(list)) {
            return false;
        }
        return EnsureHidden(clsid);
    }

    BackupValue original;
    if (!ReadPinnedValue(clsid, original)) {
        return false;
    }
    std::wstring name = BackupValueName(clsid);
    if (!Wh_SetStringValue(name.c_str(),
                           SerializeBackupValue(original).c_str())) {
        Wh_Log(L"HideOne: backup write failed for %s; not hiding",
               clsid.c_str());
        return false;
    }
    std::vector<std::wstring> list = LoadBackupList();
    AddToBackupList(list, clsid);
    if (!SaveBackupList(list)) {
        Wh_DeleteValue(name.c_str());
        return false;
    }
    if (!WritePinnedValue(clsid, 0)) {
        RemoveFromBackupList(list, clsid);
        SaveBackupList(list);
        Wh_DeleteValue(name.c_str());
        return false;
    }
    Wh_Log(L"HideOne: hid %s (original %s)", clsid.c_str(),
           SerializeBackupValue(original).c_str());
    return true;
}

// Yedeği zaten olan bir CLSID'in hâlâ gizli (0) olduğunu doğrular, değilse
// yeniden yazar (yedeğe dokunulmaz). Gizleme yazımı çöktüyse ya da değer
// dışarıdan değiştiyse onarır. Registry'ye yazıldıysa true.
bool EnsureHidden(const std::wstring& clsid) {
    BackupValue current;
    if (!ReadPinnedValue(clsid, current)) {
        return false;
    }
    if (!current.absent && current.value == 0) {
        return false;
    }
    if (!WritePinnedValue(clsid, 0)) {
        return false;
    }
    Wh_Log(L"EnsureHidden: re-hid %s", clsid.c_str());
    return true;
}

// Yedeği geri yazar ve yedek kaydını siler. Sıra: (1) registry'yi geri yaz,
// (2) listeden çıkar, (3) yedek değerini sil; her adım arasında çökme sonraki
// çalıştırmada aynı işlemi güvenle tekrarlatır. Geri yazım başarısızsa ya da
// yedek okunamıyorsa liste kaydı korunur ve sonraki turda yeniden denenir
// (false); kaydı düşürmek öğeyi orijinal değeri bilinmeden gizli bırakırdı.
// Registry değiştiyse changed true olur.
bool RestoreOne(const std::wstring& clsid, bool& changed) {
    std::wstring name = BackupValueName(clsid);
    BackupValue backup;
    if (!ReadBackupValue(clsid, backup)) {
        Wh_Log(L"RestoreOne: backup for %s could not be read; keeping the "
               L"entry and retrying later",
               clsid.c_str());
        return false;
    }

    bool ok = backup.absent ? DeletePinnedValue(clsid)
                            : WritePinnedValue(clsid, backup.value);
    if (!ok) {
        return false;
    }
    changed = true;
    Wh_Log(L"RestoreOne: restored %s (%s)", clsid.c_str(),
           SerializeBackupValue(backup).c_str());

    std::vector<std::wstring> list = LoadBackupList();
    RemoveFromBackupList(list, clsid);
    if (SaveBackupList(list)) {
        Wh_DeleteValue(name.c_str());
    }
    return true;
}

void NotifyShellChanged() {
    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
}

// Son ApplyHidden turunda çözülemeyen bir gizli isim kuralı kaldıysa true.
// RetryClsidResolution bunu görünce (en fazla kResolveRetryMs'de bir) ApplyHidden'ı
// yeniden çalıştırır.
std::atomic<bool> g_hiddenUnresolved{false};

// Ayarlardaki hidden: true kurallarını registry'ye uygular, kaldırılanları
// geri yükler. Tekrar çağrılması zararsızdır (idempotent). Çözülemeyen bir
// gizli isim kuralı varsa o turda geri yükleme yapılmaz (kuralın yedeği geri
// yüklenip öğe görünür kalmasın) ve yeniden deneme istenir.
// Mod kaldırılırken (g_unloading) hiçbir şey yapmaz: Wh_ModUninit
// RestoreAllHidden ile yedekleri geri yükler ve sonradan gelen bir tur onları
// yeniden gizlememelidir.
void ApplyHidden() {
    if (g_unloading.load()) {
        return;
    }
    HiddenLock lock;
    // Kilit beklenirken Uninit geri yüklemiş olabilir.
    if (!lock.Acquired() || g_unloading.load()) {
        return;
    }
    ComScope com;  // isim kuralları için kabuk çağrıları
    auto config = GetConfig();

    bool unresolved = false;
    std::vector<std::wstring> target = ComputeHiddenTargets(
        config->settings.navItems,
        [](std::wstring_view name) { return FindClsidByName(name); },
        &unresolved);
    g_hiddenUnresolved.store(unresolved);
    if (unresolved) {
        Wh_Log(L"ApplyHidden: unresolved hidden name rule(s); restore "
               L"skipped, will retry");
    }
    HiddenPlan plan = PlanHidden(target, LoadBackupList(), unresolved);

    bool changed = false;
    for (const std::wstring& clsid : plan.hide) {
        changed |= HideOne(clsid);
    }
    for (const std::wstring& clsid : plan.ensure) {
        changed |= EnsureHidden(clsid);
    }
    for (const std::wstring& clsid : plan.restore) {
        RestoreOne(clsid, changed);
    }
    if (changed) {
        NotifyShellChanged();
    }
}

// Bütün yedekleri geri yükler (mod kaldırılırken).
void RestoreAllHidden() {
    HiddenLock lock;
    if (!lock.Acquired()) {
        // Kilidi tutan diğer süreç kendi kapanışında geri yükler; yedekler
        // storage'da durur ve sonraki Wh_ModInit de geri yükler.
        return;
    }
    bool changed = false;
    for (const std::wstring& clsid : LoadBackupList()) {
        RestoreOne(clsid, changed);
    }
    if (changed) {
        NotifyShellChanged();
    }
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

constexpr UINT_PTR kTreeId = 0xE7;    // ağaç subclass ve zamanlayıcı kimliği
constexpr UINT_PTR kParentId = 0xE8;  // NamespaceTreeControl subclass kimliği
constexpr UINT_PTR kRetryTimerId = 0xE9;  // ertelenmiş CLSID yeniden denemesi
constexpr UINT kResortDelayMs = 50;
// Sıralama sonrası görünüm onarımı zamanlayıcısı. Değer, comctl32 / CNscTree
// zamanlayıcı kimlikleriyle çakışmasın diye ASCII "ETV3" seçildi.
constexpr UINT_PTR kViewFixTimerId = 0x45545633;
constexpr UINT kViewFixDelayMs = 150;
// Ağaç dolmaya başladıktan sonra bu süre içinde görülen Home gerçek sayılır.
constexpr unsigned long long kTreeSetupMs = 2000;
// Yeniden çizimi kapalı ağaçta RemoveExtraItems en çok bu kadar ertelenir.
constexpr int kMaxExtraRetries = 20;

// Ağaca gönderilir (PostMessage): adları yeniden uygula ve yeniden sırala.
// Wh_ModInit'te kaydedilir.
UINT g_reapplyMsg = 0;

std::mutex g_treesMutex;
std::unordered_set<HWND> g_trees;

// Kendi TVM_SORTCHILDRENCB / yeniden adlandırma çağrılarımız sürerken true.
// Her Explorer penceresinin kendi UI thread'i olduğu için thread başınadır.
thread_local bool g_sorting = false;

// Ağaç başına durum. Ağaç subclass'ının dwRefData'sında tutulur; yalnızca
// ağacın kendi thread'inde okunur ve yazılır, bu yüzden kilit gerekmez.
struct TreeState {
    // Yeniden adlandırılmış kök çocuklarının orijinal adları (g_originalNames).
    // Yalnızca yeniden adlandırılan öğeler için kayıt vardır.
    std::unordered_map<HTREEITEM, std::wstring> originalNames;
    // hidePins açıkken CNscTree'nin kurduğu (ya da ağaçtan çıkardığımız)
    // state image list; ağaçta değil burada durur. Sahibi CNscTree'dir; biz
    // yalnızca geri koyarız, asla yok etmeyiz.
    HIMAGELIST savedStateList = nullptr;
    // ResortTree bu ağaçta gerçekten TVM_SORTCHILDRENCB gönderdi. Bundan sonra
    // CNscTree'nin ağaç işlemleri görünümü bayatlatabilir; bkz. FixTreeView.
    bool reordered = false;
    // Kök çocukları değişti, henüz yeniden sıralanmadı / görünüm denetlenmedi.
    // Zamanlayıcılar (WM_TIMER) WM_PAINT'ten sonra işlenir; beklenirse ağaç
    // önce Windows'un sırasıyla çizilip sonra zıplar. Bkz. FlushBeforePaint.
    bool resortPending = false;
    bool viewFixPending = false;
    // RemoveExtraItems: ağacın ilk dolu görüldüğü an (0: henüz değil) ve
    // Home'un kurulum sırasında var olup olmadığı (varsa gerçektir, kalır).
    unsigned long long filledAt = 0;
    bool homeExpected = false;
    int extraRetries = 0;
    // Ayraç boşluğunu kapattığımız öğe (UpdateFirstDivider); yoksa nullptr.
    HTREEITEM clearedDivider = nullptr;
    // FixTreeView'in bu ağaç için uygulandığı günlüğe yazıldı mı (bir kez).
    bool viewFixLogged = false;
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

// Öğenin eşleştirmede kullanılacak adı: yeniden adlandırılmışsa orijinali,
// değilse gösterilen metin.
std::wstring_view OriginalName(const TreeState* state,
                               HTREEITEM item,
                               std::wstring_view shown) {
    if (state) {
        auto it = state->originalNames.find(item);
        if (it != state->originalNames.end()) {
            return it->second;
        }
    }
    return shown;
}

// Metin geçerliyse onu, null ya da LPSTR_TEXTCALLBACKW ise boş görünüm döner.
std::wstring_view TextOf(LPCWSTR text) {
    if (!text || text == LPSTR_TEXTCALLBACKW) {
        return {};
    }
    return text;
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

HTREEITEM GetRootItem(HWND tree) {
    return reinterpret_cast<HTREEITEM>(
        SendMessageW(tree, TVM_GETNEXTITEM, TVGN_ROOT, 0));
}

// item, gizli kökün (ilk kök öğe) doğrudan çocuğu mu?
bool IsRootChild(HWND tree, HTREEITEM item) {
    if (!item || item == TVI_ROOT) {
        return false;
    }
    HTREEITEM root = GetRootItem(tree);
    if (!root || item == root) {
        return false;
    }
    HTREEITEM parent = reinterpret_cast<HTREEITEM>(SendMessageW(
        tree, TVM_GETNEXTITEM, TVGN_PARENT, reinterpret_cast<LPARAM>(item)));
    return parent == root;
}

void ArmResort(HWND tree) {
    // Aynı kimlikle SetTimer zamanlayıcıyı yeniden başlatır (debounce).
    SetTimer(tree, kTreeId, kResortDelayMs, nullptr);
    if (TreeState* state = GetTreeState(tree)) {
        state->resortPending = true;
    }
}

using TargetMap = std::unordered_map<LPARAM, int>;

int CALLBACK CompareByTarget(LPARAM a, LPARAM b, LPARAM context) {
    const auto& map = *reinterpret_cast<const TargetMap*>(context);
    auto ia = map.find(a);
    auto ib = map.find(b);
    int ka = ia == map.end() ? INT_MAX : ia->second;
    int kb = ib == map.end() ? INT_MAX : ib->second;
    return ka < kb ? -1 : (ka > kb ? 1 : 0);
}

// ResortTree süresince g_sorting'i true tutar, çıkışta eski değere döner.
struct SortingGuard {
    bool previous = g_sorting;
    SortingGuard() { g_sorting = true; }
    ~SortingGuard() { g_sorting = previous; }
    SortingGuard(const SortingGuard&) = delete;
    SortingGuard& operator=(const SortingGuard&) = delete;
};

// Yeniden sıralanmış bir ağaçta görünüm onarımını (yeniden) kurar (debounce).
// Kendi işlemlerimiz (g_sorting) ve mod kaldırılırken kurulmaz; aksi halde
// onarımın kendi TVM_SELECTITEM / WM_SETREDRAW çağrıları sonsuza dek
// yeniden kurardı.
void ArmViewFix(HWND tree, TreeState* state) {
    if (state && state->reordered && !g_sorting && !g_unloading.load()) {
        state->viewFixPending = true;
        SetTimer(tree, kViewFixTimerId, kViewFixDelayMs, nullptr);
    }
}

// comctl32'ye öğe konumlarını yeniden hesaplatır: yeniden çizim kapatılıp
// açılınca iç "gösterilen indeks" değerleri yeniden hesaplanır (öğe
// yüksekliğini yeniden ayarlamak bunu yapmaz). WM_SETREDRAW(FALSE) WS_VISIBLE
// bitini temizler; bit zaten temizse CNscTree bir toplu işlemin ortasındadır
// (yeniden çizim kapalı) ve ona dokunmayız, aksi halde çizimi erken açardık.
// Yeniden çizim etkinse FALSE/TRUE gönderir ve true döner. Ağacın thread'inde
// çağrılmalıdır; WM_SETREDRAW zamanlayıcıyı yeniden kurmaz (alt sınıf
// listesinde yok).
bool RecomputeTreeLayout(HWND tree) {
    if (!(GetWindowLongPtrW(tree, GWL_STYLE) & WS_VISIBLE)) {
        return false;
    }
    SendMessageW(tree, WM_SETREDRAW, FALSE, 0);
    SendMessageW(tree, WM_SETREDRAW, TRUE, 0);
    return true;
}

// Sıralamadan sonra CNscTree'nin ek ağaç işlemleri (çocuk ekleme, genişletme,
// seçim) comctl32'nin görünüm durumunu yeniden bayatlatabilir: ilk görünür
// öğe sıralama öncesi öğe kalır, kaydırma aralığı 0 olur ve sol menü boş
// çizilir. Bu işlemler durulunca çalışır ve kendini denetler: kullanıcı
// kaydırdıysa ya da ilk görünür öğe zaten kök / ilk çocuksa dokunmaz. Aksi
// halde yeniden çizimi kapatıp açarak (iç konumları yeniden hesaplatır;
// RecomputeTreeLayout) ilk çocuğu ilk görünür yapar. Yeniden çizim kapalıysa
// (CNscTree toplu işlemde) seçim yapılmaz, zamanlayıcı yeniden kurulur.
// Ağacın thread'inde çağrılmalıdır.
void FixTreeView(HWND tree) {
    TreeState* state = GetTreeState(tree);
    if (!state || !state->reordered || g_unloading.load()) {
        return;
    }
    HTREEITEM root = GetRootItem(tree);
    if (!root) {
        return;
    }
    HTREEITEM firstChild = TreeView_GetChild(tree, root);
    HTREEITEM top = TreeView_GetFirstVisible(tree);

    SCROLLINFO si{};
    si.cbSize = sizeof(si);
    si.fMask = SIF_RANGE | SIF_POS | SIF_PAGE;
    bool scrolled = GetScrollInfo(tree, SB_VERT, &si) && si.nPos > si.nMin;

    if (!firstChild ||
        !NeedsViewFix(scrolled, top != nullptr,
                      top == root || top == firstChild)) {
        return;
    }

    SortingGuard guard;
    if (!RecomputeTreeLayout(tree)) {
        // Yeniden çizim kapalı: CNscTree toplu işlemin ortasında. Sonra dene.
        SetTimer(tree, kViewFixTimerId, kViewFixDelayMs, nullptr);
        return;
    }
    if (!TreeView_SelectSetFirstVisible(tree, firstChild)) {
        Wh_Log(L"FixTreeView: resetting the first visible item failed");
    }
    InvalidateRect(tree, nullptr, TRUE);
    if (!state->viewFixLogged) {
        state->viewFixLogged = true;
        Wh_Log(L"FixTreeView: repaired stale view of nav tree");
    }
}

// Kökün çocuklarını ayarlara göre yeniden sıralar. Ağacın thread'inde
// çağrılmalıdır. g_sorting yalnızca TVM_SORTCHILDRENCB değil tüm işlem boyunca
// tutulur: callback metinli öğelerde TVM_GETITEMW ebeveyne TVN_GETDISPINFOW
// gönderir ve ebeveynin buna tepkisi (ör. TVM_SETITEMW) zamanlayıcıyı yeniden
// kurup sonsuz bir döngü başlatmamalıdır.
void SortRootChildren(HWND tree) {
    SortingGuard guard;

    TreeState* state = GetTreeState(tree);
    if (state) {
        state->resortPending = false;
    }
    HTREEITEM root = GetRootItem(tree);
    if (!root) {
        return;
    }

    std::vector<NavEntry> entries;
    std::vector<LPARAM> params;
    std::vector<HTREEITEM> items;
    for (HTREEITEM item = TreeView_GetChild(tree, root); item;
         item = TreeView_GetNextSibling(tree, item)) {
        wchar_t text[MAX_PATH] = L"";
        TVITEMW tvi{};
        tvi.mask = TVIF_HANDLE | TVIF_TEXT | TVIF_STATE | TVIF_PARAM;
        tvi.hItem = item;
        tvi.stateMask = TVIS_STATEIMAGEMASK;
        tvi.pszText = text;
        tvi.cchTextMax = ARRAYSIZE(text);
        if (!SendMessageW(tree, TVM_GETITEMW, 0,
                          reinterpret_cast<LPARAM>(&tvi))) {
            Wh_Log(L"ResortTree: TVM_GETITEMW failed, skipping");
            return;
        }
        bool pinned = ((tvi.state & TVIS_STATEIMAGEMASK) >> 12) == 1;
        // Sıralama her zaman orijinal ada göre yapılır.
        entries.push_back(
            {std::wstring(OriginalName(state, item, TextOf(tvi.pszText))),
             pinned});
        params.push_back(tvi.lParam);
        items.push_back(item);
    }

    auto config = GetConfig();
    std::vector<int> order =
        ComputeOrder(entries, config->settings.navItems,
                     config->effectiveMatch, config->settings.pinnedPosition);

    bool identity = true;
    for (size_t i = 0; i < order.size(); i++) {
        if (order[i] != static_cast<int>(i)) {
            identity = false;
            break;
        }
    }
    if (identity) {
        return;
    }

    TargetMap target;
    for (size_t i = 0; i < order.size(); i++) {
        target[params[order[i]]] = static_cast<int>(i);
    }
    if (target.size() != params.size()) {
        Wh_Log(L"ResortTree: duplicate item lParam, skipping");
        return;
    }

    // comctl32 sıralamada ilk görünür öğeyi güncellemez: sıralamadan önceki
    // ilk çocuk "ilk görünür" kalır ve ağaç bir gezinmeye kadar boş çizilir
    // (RT4). Sıralamadan önce ilk görünür öğe alınır, sonra yeniden kurulur.
    HTREEITEM top = TreeView_GetFirstVisible(tree);
    TopItem before;
    if (top == root) {
        before = {TopItemKind::Root, -1};
    } else if (top) {
        before = {TopItemKind::Other, -1};
        for (size_t i = 0; i < items.size(); i++) {
            if (items[i] == top) {
                before = {TopItemKind::RootChild, static_cast<int>(i)};
                break;
            }
        }
    }

    TVSORTCB sort{};
    sort.hParent = root;
    sort.lpfnCompare = CompareByTarget;
    sort.lParam = reinterpret_cast<LPARAM>(&target);
    SendMessageW(tree, TVM_SORTCHILDRENCB, 0, reinterpret_cast<LPARAM>(&sort));
    if (state) {
        // Sıralamadan sonraki CNscTree işlemleri görünümü yeniden bayatlatabilir;
        // ertelenmiş FixTreeView bunu denetler.
        state->reordered = true;
    }

    // comctl32, TVM_SORTCHILDRENCB sonrasında öğelerin iç "gösterilen indeks"
    // değerlerini yeniden hesaplamaz. Yeniden çizimi kapatıp açmak bu
    // hesaplamayı zorlar (RecomputeTreeLayout); aksi halde aşağıdaki ilk
    // görünür öğe sıfırlaması etkisiz kalır ve sol menü boş çizilir. Yeniden
    // çizim kapalıysa (CNscTree toplu işlemde) sıfırlama atlanır; ertelenmiş
    // FixTreeView halleder. (Hemen yapılan bu onarım, sonraki işlemlerce
    // bozulabilir; kalıcısı FixTreeView'dir.)
    bool layoutRecomputed = RecomputeTreeLayout(tree);

    TopItem after = FirstVisibleAfterSort(order, before);
    HTREEITEM newTop = nullptr;
    switch (after.kind) {
        case TopItemKind::Root:
            newTop = root;
            break;
        case TopItemKind::RootChild:
            newTop = items[after.index];
            break;
        case TopItemKind::Other:
            newTop = top;
            break;
        case TopItemKind::None:
            break;
    }
    if (layoutRecomputed && newTop &&
        !TreeView_SelectSetFirstVisible(tree, newTop)) {
        Wh_Log(L"ResortTree: resetting the first visible item failed");
    }
    InvalidateRect(tree, nullptr, TRUE);

    // ResortTree g_sorting altında çalıştığı için sıralama mesajı zamanlayıcıyı
    // kurmadı; ilk onarım denetimi burada kurulur.
    if (state && !g_unloading.load()) {
        state->viewFixPending = true;
        SetTimer(tree, kViewFixTimerId, kViewFixDelayMs, nullptr);
    }
}

// Kabuk yenilemesinin eklediği fazladan öğeleri kaldırır (FindExtraItems).
// Yalnızca zamanlayıcıdan, ağaç durulunca çağrılır: CNscTree eklediği öğenin
// tutamacını hâlâ kullanıyor olabileceği için ekleme ya da boyama sırasında
// silinmez; yeniden çizim kapalıysa (toplu işlem) ertelenir.
void RemoveExtraItems(HWND tree) {
    TreeState* state = GetTreeState(tree);
    HTREEITEM root = GetRootItem(tree);
    if (!state || !root || g_unloading.load()) {
        return;
    }
    if (!(GetWindowLongPtrW(tree, GWL_STYLE) & WS_VISIBLE)) {
        if (state->extraRetries < kMaxExtraRetries) {
            state->extraRetries++;
            ArmResort(tree);
        }
        return;
    }
    state->extraRetries = 0;

    auto config = GetConfig();
    HTREEITEM caret = TreeView_GetSelection(tree);
    std::vector<RootItem> items;
    std::vector<HTREEITEM> handles;
    {
        SortingGuard guard;
        for (HTREEITEM item = TreeView_GetChild(tree, root); item;
             item = TreeView_GetNextSibling(tree, item)) {
            wchar_t text[MAX_PATH] = L"";
            TVITEMW tvi{};
            tvi.mask = TVIF_HANDLE | TVIF_TEXT | TVIF_STATE;
            tvi.hItem = item;
            tvi.stateMask = TVIS_STATEIMAGEMASK;
            tvi.pszText = text;
            tvi.cchTextMax = ARRAYSIZE(text);
            if (!SendMessageW(tree, TVM_GETITEMW, 0,
                              reinterpret_cast<LPARAM>(&tvi))) {
                return;
            }
            RootItem entry;
            entry.name = OriginalName(state, item, TextOf(tvi.pszText));
            entry.pinned = ((tvi.state & TVIS_STATEIMAGEMASK) >> 12) == 1;
            entry.busy = item == caret || TreeView_GetChild(tree, item);
            items.push_back(std::move(entry));
            handles.push_back(item);
        }
    }
    if (items.empty()) {
        return;
    }

    unsigned long long now = GetTickCount64();
    if (!state->filledAt) {
        state->filledAt = now;
    }
    if (now - state->filledAt < kTreeSetupMs && !config->homeName.empty()) {
        for (const RootItem& item : items) {
            if (!item.pinned && NamesEqual(item.name, config->homeName)) {
                state->homeExpected = true;
            }
        }
    }

    for (int i : FindExtraItems(items, config->thisPcName, config->homeName,
                                !state->homeExpected)) {
        Wh_Log(L"RemoveExtraItems: removing \"%s\"", items[i].name.c_str());
        TreeView_DeleteItem(tree, handles[i]);
    }
}

int GetItemIntegral(HWND tree, HTREEITEM item) {
    TVITEMEXW tvi{};
    tvi.mask = TVIF_HANDLE | TVIF_INTEGRAL;
    tvi.hItem = item;
    return SendMessageW(tree, TVM_GETITEMW, 0, reinterpret_cast<LPARAM>(&tvi))
               ? tvi.iIntegral
               : 0;
}

void SetItemIntegral(HWND tree, HTREEITEM item, int integral) {
    TVITEMEXW tvi{};
    tvi.mask = TVIF_HANDLE | TVIF_INTEGRAL;
    tvi.hItem = item;
    tvi.iIntegral = integral;
    SendMessageW(tree, TVM_SETITEMW, 0, reinterpret_cast<LPARAM>(&tvi));
}

// Explorer grup ayracını öğenin yüksekliğini ikiye katlayıp (iIntegral = 2)
// üstüne çizerek yapar. Sıralamayla en üste gelen öğede ayraç anlamsızdır:
// boşluk burada kapatılır, çizgi CNscTree_DrawDivider_Hook'ta atlanır. Öğe
// artık ilk değilse ya da restore verilirse boşluk geri açılır.
void UpdateFirstDivider(HWND tree, bool restore = false) {
    TreeState* state = GetTreeState(tree);
    HTREEITEM root = GetRootItem(tree);
    if (!state || !root) {
        return;
    }
    SortingGuard guard;
    // state->reordered'a bakılmaz: mod yeniden yüklendiğinde ağaç zaten sıralı
    // ama ayraç önceki yüklemeden kalmış olabilir.
    HTREEITEM first = restore || g_unloading.load()
                          ? nullptr
                          : TreeView_GetChild(tree, root);
    bool changed = false;
    if (state->clearedDivider && state->clearedDivider != first) {
        SetItemIntegral(tree, state->clearedDivider, 2);
        state->clearedDivider = nullptr;
        changed = true;
    }
    if (first && GetItemIntegral(tree, first) == 2) {
        SetItemIntegral(tree, first, 1);
        state->clearedDivider = first;
        changed = true;
    }
    if (changed && !g_unloading.load()) {
        state->viewFixPending = true;
        SetTimer(tree, kViewFixTimerId, kViewFixDelayMs, nullptr);
    }
}

void ResortTree(HWND tree) {
    SortRootChildren(tree);
    UpdateFirstDivider(tree);
}

// Bekleyen sıralamayı ve görünüm onarımını WM_PAINT işlenmeden hemen önce
// uygular; böylece ağaç hiçbir zaman sıralanmamış çizilmez. Yalnızca bir
// değişiklikten sonraki ilk boyamada iş yapar. Zamanlayıcılar durdurulmaz:
// işlemler durulunca son denetimi (ve CLSID yeniden denemesini) onlar yapar;
// sıra zaten doğruysa hiçbir şey değiştirmezler.
void FlushBeforePaint(HWND tree, TreeState* state) {
    if (!state || g_sorting || g_unloading.load()) {
        return;
    }
    if (state->resortPending) {
        ResortTree(tree);
    }
    if (state->viewFixPending) {
        state->viewFixPending = false;
        FixTreeView(tree);
    }
}

// Kökün çocuklarının metnini geçerli kurallara göre yeni ada ya da (kural
// kaldırıldıysa / newName boşaldıysa) orijinal ada çevirir. Ağacın thread'inde
// çağrılmalıdır. Kendi TVM_SETITEMW çağrılarımız zamanlayıcıyı kurmasın diye
// SortingGuard altında çalışır.
void ReapplyNames(HWND tree) {
    TreeState* state = GetTreeState(tree);
    if (!state) {
        return;
    }
    SortingGuard guard;

    HTREEITEM root = GetRootItem(tree);
    if (!root) {
        return;
    }

    auto config = GetConfig();
    const auto& rules = config->settings.navItems;
    const auto& match = config->effectiveMatch;
    for (HTREEITEM item = TreeView_GetChild(tree, root); item;
         item = TreeView_GetNextSibling(tree, item)) {
        // Callback metinli öğelerde bu çağrı TVN_GETDISPINFOW üretir; ebeveyn
        // subclass'ı metni zaten geçerli kurala göre verir ve kaydı günceller,
        // bu yüzden aşağıda shown == desired olur ve öğe callback kalır.
        wchar_t text[MAX_PATH] = L"";
        TVITEMW tvi{};
        tvi.mask = TVIF_HANDLE | TVIF_TEXT;
        tvi.hItem = item;
        tvi.pszText = text;
        tvi.cchTextMax = ARRAYSIZE(text);
        if (!SendMessageW(tree, TVM_GETITEMW, 0,
                          reinterpret_cast<LPARAM>(&tvi))) {
            continue;
        }
        std::wstring shown(TextOf(tvi.pszText));
        std::wstring original(OriginalName(state, item, shown));
        std::wstring desired(DisplayNameFor(rules, match, original));

        // Kayıt, TVM_SETITEMW'den önce güncellenir: subclass gelen metni bu
        // kayda göre yorumlar ve hiçbir şeyi değiştirmeden iletir.
        if (desired != original) {
            state->originalNames[item] = original;
        } else {
            state->originalNames.erase(item);
        }
        if (shown == desired) {
            continue;
        }

        TVITEMW set{};
        set.mask = TVIF_HANDLE | TVIF_TEXT;
        set.hItem = item;
        set.pszText = desired.data();
        if (!SendMessageW(tree, TVM_SETITEMW, 0,
                          reinterpret_cast<LPARAM>(&set))) {
            Wh_Log(L"ReapplyNames: TVM_SETITEMW failed");
        }
    }
    // Callback metinli öğeler yeniden çizildiğinde yeni adı alır.
    InvalidateRect(tree, nullptr, FALSE);
}

LRESULT OnInsertItem(HWND tree, TreeState* state, WPARAM wParam,
                     LPARAM lParam) {
    const auto* tvis = reinterpret_cast<const TVINSERTSTRUCTW*>(lParam);
    // Kök henüz yoksa bu ekleme kökün kendisidir (hParent = TVI_ROOT);
    // sıralanacak ya da yeniden adlandırılacak çocuk değildir.
    HTREEITEM root = GetRootItem(tree);
    bool rootChild = root && tvis->hParent == root;

    // Kural yeni ad veriyorsa metni yeni adla değiştirilmiş yerel bir kopya
    // iletilir. Ağaç metni ekleme sırasında kopyalar; display bu çağrı
    // boyunca yaşar.
    TVINSERTSTRUCTW copy{};
    std::wstring original;
    std::wstring display;
    LPARAM forwarded = lParam;
    const TVITEMW& item = tvis->item;
    std::wstring_view text =
        (item.mask & TVIF_TEXT) ? TextOf(item.pszText) : std::wstring_view();
    if (rootChild && state && !text.empty()) {
        auto config = GetConfig();
        std::wstring_view newName = NewNameFor(
            config->settings.navItems, config->effectiveMatch, text);
        if (!newName.empty()) {
            original = text;
            display = newName;
            copy = *tvis;
            copy.item.pszText = display.data();
            forwarded = reinterpret_cast<LPARAM>(&copy);
        }
    }

    // Kendi yeniden yazmamız da SortingGuard altında iletilir (R8).
    LRESULT result;
    if (forwarded != lParam) {
        SortingGuard guard;
        result = DefSubclassProc(tree, TVM_INSERTITEMW, wParam, forwarded);
    } else {
        result = DefSubclassProc(tree, TVM_INSERTITEMW, wParam, lParam);
    }

    auto inserted = reinterpret_cast<HTREEITEM>(result);
    if (inserted && state) {
        // Yeni öğe silinmiş bir öğenin tutamacını yeniden kullanıyor olabilir;
        // eski kayıt her durumda üzerine yazılır ya da silinir.
        if (forwarded != lParam) {
            state->originalNames[inserted] = std::move(original);
        } else {
            state->originalNames.erase(inserted);
        }
    }
    if (rootChild && inserted && !g_sorting) {
        ArmResort(tree);
    }
    return result;
}

LRESULT OnDeleteItem(HWND tree, TreeState* state, WPARAM wParam,
                     LPARAM lParam) {
    auto item = reinterpret_cast<HTREEITEM>(lParam);
    // Kontroller silmeden önce yapılmalı; sonra öğe geçersizdir. TVI_ROOT ya
    // da NULL tüm öğeleri, kök ise tüm kök çocuklarını siler.
    HTREEITEM root = GetRootItem(tree);
    bool all = !item || item == TVI_ROOT || item == root;
    bool rootChild = !all && IsRootChild(tree, item);

    LRESULT result = DefSubclassProc(tree, TVM_DELETEITEM, wParam, lParam);
    if (result && state) {
        if (all) {
            state->originalNames.clear();
            state->clearedDivider = nullptr;
        } else {
            state->originalNames.erase(item);
            if (state->clearedDivider == item) {
                state->clearedDivider = nullptr;
            }
        }
    }
    if (rootChild && result && !g_sorting) {
        ArmResort(tree);
    }
    return result;
}

LRESULT OnSetItem(HWND tree, TreeState* state, WPARAM wParam, LPARAM lParam) {
    const auto* tvi = reinterpret_cast<const TVITEMW*>(lParam);
    // Yalnızca pin (state image) ya da metin değişiklikleri sırayı etkiler;
    // hover/seçim durum değişiklikleri yok sayılır.
    bool pinChange =
        (tvi->mask & TVIF_STATE) && (tvi->stateMask & TVIS_STATEIMAGEMASK);
    bool textChange = (tvi->mask & TVIF_TEXT) != 0;
    // Explorer ayracı yeniden kurarsa UpdateFirstDivider tekrar bakmalıdır.
    bool dividerChange = (tvi->mask & TVIF_INTEGRAL) && !g_sorting;
    if (dividerChange && state && state->clearedDivider == tvi->hItem) {
        state->clearedDivider = nullptr;
    }
    bool rootChild = (pinChange || textChange || dividerChange) &&
                     IsRootChild(tree, tvi->hItem);
    bool rename = rootChild && textChange && state;

    // Metin bizim gösterdiğimiz yeni adsa olduğu gibi iletilir; yeni bir
    // orijinalse ve kural yeni ad veriyorsa metni değiştirilmiş yerel bir kopya
    // iletilir. update.display bu çağrı boyunca yaşar.
    TVITEMEXW copy{};
    NameUpdate update;
    bool tracked = false;
    LPARAM forwarded = lParam;
    std::wstring_view text = TextOf(tvi->pszText);
    if (rename && !text.empty()) {
        auto config = GetConfig();
        auto it = state->originalNames.find(tvi->hItem);
        update = ResolveIncomingText(
            config->settings.navItems, config->effectiveMatch,
            it == state->originalNames.end() ? nullptr : &it->second, text);
        tracked = true;
        if (update.display != text) {
            // Uzantılı alanlar yalnızca maskede istenirse okunur; çağıran
            // TVITEMW geçmiş olabileceği için yalnızca o kadarı kopyalanır.
            bool ex = (tvi->mask &
                       (TVIF_INTEGRAL | TVIF_STATEEX | TVIF_EXPANDEDIMAGE)) != 0;
            std::memcpy(&copy, tvi, ex ? sizeof(TVITEMEXW) : sizeof(TVITEMW));
            copy.pszText = update.display.data();
            forwarded = reinterpret_cast<LPARAM>(&copy);
        }
    }

    // Kendi yeniden yazmamız da SortingGuard altında iletilir (R8).
    LRESULT result;
    if (forwarded != lParam) {
        SortingGuard guard;
        result = DefSubclassProc(tree, TVM_SETITEMW, wParam, forwarded);
    } else {
        result = DefSubclassProc(tree, TVM_SETITEMW, wParam, lParam);
    }

    if (result && rename) {
        // Callback ya da boş metinde kayıt silinir; callback metin ebeveyn
        // subclass'ında yeniden kaydedilir.
        if (tracked && update.display != update.original) {
            state->originalNames[tvi->hItem] = std::move(update.original);
        } else {
            state->originalNames.erase(tvi->hItem);
        }
    }
    if (rootChild && result && !g_sorting) {
        ArmResort(tree);
    }
    return result;
}

// Bağlı tüm ağaçlara adları yeniden uygulama + yeniden sıralama mesajı
// bırakır. Bloklamaz: her ağaç mesajı kendi thread'inde işler. Tutamaç bu
// arada başka bir pencereye geçmişse kayıtlı mesaj o pencerece yok sayılır.
void PostReapplyToAllTrees() {
    if (!g_reapplyMsg) {
        return;
    }
    std::vector<HWND> trees;
    {
        std::lock_guard<std::mutex> lock(g_treesMutex);
        trees.assign(g_trees.begin(), g_trees.end());
    }
    for (HWND tree : trees) {
        PostMessageW(tree, g_reapplyMsg, 0, 0);
    }
}

// Mevcut Config'te çözülemeyen CLSID kuralı varsa (ör. Phone Link isim alanı
// Explorer açılışında henüz hazır değildi) çözümü yeniden dener; çözülemeyen
// gizli isim kuralı varsa (g_hiddenUnresolved) ApplyHidden'ı yeniden çalıştırır.
// Süreç genelinde en fazla kResolveRetryMs'de bir dener; süre dolmamışsa kalan
// süre için bu ağaçta bir zamanlayıcı kurar. Ağacın (STA) UI thread'inde
// çağrılır. Kabuk çağrıları hiçbir kilit tutulmadan yapılır (ApplyHidden yalnızca
// adlı gizleme kilidini alır ve hiçbir pencere işlemi yapmaz; kilit başka bir
// Explorer sürecinde tutuluyorsa en fazla kHiddenLockTimeoutMs bekler, bu da
// yalnızca çözülemeyen gizli isim kuralı varken olur).
void RetryClsidResolution(HWND tree) {
    if (g_unloading.load()) {
        return;
    }
    auto base = GetConfig();
    bool hiddenPending = g_hiddenUnresolved.load();
    if (!hiddenPending &&
        !HasUnresolvedClsid(base->settings.navItems, base->effectiveMatch)) {
        return;
    }

    unsigned long long now = GetTickCount64();
    unsigned long long last = g_lastResolveAttempt.load();
    unsigned long long wait = RetryDelay(now, last, kResolveRetryMs);
    if (wait) {
        SetTimer(tree, kRetryTimerId, static_cast<UINT>(wait), nullptr);
        return;
    }
    // Aynı anda başka bir thread de denemek isteyebilir; yalnızca biri kazanır.
    if (!g_lastResolveAttempt.compare_exchange_strong(last, now)) {
        return;
    }

    // Gizli isim kuralı çözülemiyordu; şimdi çözülürse gizlenir ve (bekleyen)
    // geri yüklemeler de yapılır. Sonuç bayrağı ApplyHidden günceller; çözülene
    // kadar bir sonraki tetiklemede yine denenir.
    if (hiddenPending) {
        ApplyHidden();
    }

    std::vector<std::wstring> match = base->effectiveMatch;
    match.resize(base->settings.navItems.size());
    {
        // UI thread zaten STA'dır; bu çağrı S_FALSE döner ve CoUninitialize
        // yalnızca bu sayacı dengeler. Başka modda başlatılmışsa dokunulmaz.
        ComScope com;
        for (size_t i = 0; i < match.size(); i++) {
            const std::wstring& rule = base->settings.navItems[i].match;
            if (IsClsidString(rule) && match[i].empty()) {
                match[i] = ResolveClsidDisplayName(rule);
            }
        }
    }
    if (match == base->effectiveMatch) {
        return;  // hâlâ çözülemedi; bir sonraki tetiklemede yeniden denenir
    }

    auto config = std::make_shared<Config>();
    config->settings = base->settings;
    config->effectiveMatch = std::move(match);
    config->thisPcName = base->thisPcName;
    config->homeName = base->homeName;
    std::shared_ptr<const Config> old;
    {
        std::lock_guard<std::mutex> lock(g_configMutex);
        if (g_config != base) {
            // Bu arada ayarlar yeniden yüklendi; o yükleme kendi çözümünü yaptı.
            return;
        }
        old = std::exchange(g_config, std::move(config));
    }
    Wh_Log(L"RetryClsidResolution: resolved CLSID rule(s) late");
    PostReapplyToAllTrees();
}

LRESULT CALLBACK ParentSubclassProc(HWND, UINT, WPARAM, LPARAM, UINT_PTR,
                                    DWORD_PTR);

// ----- Pin ikonları -----
// Quick Access pin ikonları ağacın state image list'iyle çizilir. hidePins
// açıkken CNscTree'nin TVM_SETIMAGELIST(TVSIL_STATE) çağrıları subclass'ta
// yakalanır: liste ağaca kurulmaz, TreeState::savedStateList'te tutulur ve
// çağırana ağacın vereceği cevap (önceki liste) döner. Öğelerin stateImg
// bitlerine dokunulmaz; pinli algılama sürer. hidePins kapanınca saklı liste
// ağaca geri konur, böylece açık pencerelerde ikonlar hemen geri gelir.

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

// Ağacın subclass'larını kaldırır, zamanlayıcısını öldürür ve durumunu serbest
// bırakır. Ağacın thread'inde çağrılmalıdır. windowDestroyed, pencerenin
// WM_NCDESTROY'unda true verilir: yok olan ağaca image list geri konmaz.
void DetachTree(HWND tree, bool windowDestroyed = false) {
    KillTimer(tree, kTreeId);
    KillTimer(tree, kRetryTimerId);
    KillTimer(tree, kViewFixTimerId);
    TreeState* state = GetTreeState(tree);
    if (state && !windowDestroyed) {
        UpdateFirstDivider(tree, true);
    }
    if (state && state->savedStateList && !windowDestroyed) {
        OwnStateListCall own;
        if (!TreeView_GetImageList(tree, TVSIL_STATE)) {
            TreeView_SetImageList(tree, state->savedStateList, TVSIL_STATE);
        }
        state->savedStateList = nullptr;
    }
    RemoveWindowSubclass(tree, TreeSubclassProc, kTreeId);
    if (HWND parent = GetAncestor(tree, GA_PARENT)) {
        RemoveWindowSubclass(parent, ParentSubclassProc, kParentId);
    }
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
    if (msg == g_reapplyMsg && g_reapplyMsg) {
        ReapplyNames(hwnd);
        ResortTree(hwnd);
        return 0;
    }
    switch (msg) {
        case TVM_INSERTITEMW:
            if (lParam) {
                LRESULT result = OnInsertItem(hwnd, state, wParam, lParam);
                ArmViewFix(hwnd, state);
                return result;
            }
            break;

        case TVM_DELETEITEM: {
            LRESULT result = OnDeleteItem(hwnd, state, wParam, lParam);
            ArmViewFix(hwnd, state);
            return result;
        }

        case TVM_SETITEMW:
            if (lParam) {
                LRESULT result = OnSetItem(hwnd, state, wParam, lParam);
                ArmViewFix(hwnd, state);
                return result;
            }
            break;

        // Sıralamadan sonra görünümü bayatlatabilen diğer ağaç işlemleri.
        case TVM_EXPAND:
        case TVM_SELECTITEM:
        case TVM_ENSUREVISIBLE:
        case TVM_SORTCHILDREN:
        case TVM_SORTCHILDRENCB: {
            LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
            ArmViewFix(hwnd, state);
            return result;
        }

        case TVM_SETIMAGELIST:
            if (wParam == TVSIL_STATE && state && !t_ownStateListCall &&
                !g_unloading.load() && GetConfig()->settings.hidePins) {
                return OnSetStateImageList(
                    hwnd, state, reinterpret_cast<HIMAGELIST>(lParam));
            }
            break;

        case WM_TIMER:
            if (wParam == kTreeId) {
                KillTimer(hwnd, kTreeId);
                // Yeni çözülürse Config yayınlanır ve tüm ağaçlara (bu ağaç
                // dahil) yeniden uygulama mesajı bırakılır.
                RetryClsidResolution(hwnd);
                RemoveExtraItems(hwnd);
                ResortTree(hwnd);
                return 0;
            }
            if (wParam == kRetryTimerId) {
                KillTimer(hwnd, kRetryTimerId);
                RetryClsidResolution(hwnd);
                return 0;
            }
            if (wParam == kViewFixTimerId) {
                KillTimer(hwnd, kViewFixTimerId);
                FixTreeView(hwnd);
                return 0;
            }
            break;

        // Vurgu kancası yalnızca bu çağrılar sürerken müdahale eder.
        case WM_PAINT:
        case WM_PRINTCLIENT: {
            if (msg == WM_PAINT) {
                FlushBeforePaint(hwnd, state);
            }
            PaintingTreeScope paintScope(hwnd);
            return DefSubclassProc(hwnd, msg, wParam, lParam);
        }

        case WM_NCDESTROY:
            DetachTree(hwnd, true);
            break;
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

// Callback metinli bir kök çocuğunun TVN_GETDISPINFOW cevabını kurala göre
// yeni adla değiştirir ve orijinal adı kaydeder. buffer/cchBuffer, ağacın
// bildirimden önce verdiği tampondur. Yeni ad bu tampona kopyalanır ve
// pszText ona geri çevrilir; böylece ağacın elinde bizim belleğimize işaret
// eden bir gösterici kalmaz.
void FixDispInfo(NMTVDISPINFOW* info, LPWSTR buffer, int cchBuffer) {
    HWND tree = info->hdr.hwndFrom;
    TVITEMW& item = info->item;
    if (!(item.mask & TVIF_TEXT)) {
        return;
    }
    std::wstring_view text = TextOf(item.pszText);
    if (text.empty()) {
        return;
    }
    TreeState* state = GetTreeState(tree);
    if (!state || !IsRootChild(tree, item.hItem)) {
        return;
    }

    auto config = GetConfig();
    std::wstring_view newName =
        NewNameFor(config->settings.navItems, config->effectiveMatch, text);
    if (newName.empty() || !buffer || buffer == LPSTR_TEXTCALLBACKW ||
        cchBuffer <= 0) {
        // Yeniden adlandırma yok ya da yazılabilecek bir tampon yok: öğe
        // orijinal adıyla gösterilir.
        state->originalNames.erase(item.hItem);
        return;
    }
    // text ebeveynin tamponunu (buffer olabilir) gösterir; üzerine yazmadan
    // önce kopyalanır.
    state->originalNames[item.hItem] = std::wstring(text);
    std::wstring name(newName);
    // Sığmazsa kesilir; StringCchCopyW her durumda sonlandırıcı yazar.
    StringCchCopyW(buffer, static_cast<size_t>(cchBuffer), name.c_str());
    item.pszText = buffer;
}

LRESULT CALLBACK ParentSubclassProc(HWND hwnd,
                                    UINT msg,
                                    WPARAM wParam,
                                    LPARAM lParam,
                                    UINT_PTR idSubclass,
                                    DWORD_PTR) {
    switch (msg) {
        case WM_NOTIFY: {
            auto* hdr = reinterpret_cast<NMHDR*>(lParam);
            if (hdr && hdr->code == TVN_GETDISPINFOW) {
                auto* info = reinterpret_cast<NMTVDISPINFOW*>(lParam);
                // Ebeveyn pszText'i kendi belleğine yönlendirebilir; ağacın
                // asıl tamponu önceden saklanır.
                LPWSTR buffer = info->item.pszText;
                int cchBuffer = info->item.cchTextMax;
                LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
                FixDispInfo(info, buffer, cchBuffer);
                return result;
            }
            break;
        }

        case WM_NCDESTROY:
            RemoveWindowSubclass(hwnd, ParentSubclassProc, idSubclass);
            break;
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

// Ağacın thread'inde çağrılmalıdır. Tekrar çağrılması zararsızdır. Ebeveyn
// (NamespaceTreeControl) de hemen subclass edilir: mod yüklenmeden önce
// eklenmiş callback metinli öğeler de TVN_GETDISPINFOW ile yeniden adlandırılır.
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
    HWND parent = GetAncestor(tree, GA_PARENT);
    if (!parent ||
        !SetWindowSubclass(parent, ParentSubclassProc, kParentId, 0)) {
        Wh_Log(L"AttachTree: parent subclass failed for %p; callback names "
               L"will not be renamed",
               tree);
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

// ===== XAML (tabs and command bar) =====
// Explorer'ın üst bölümü (tablar, adres satırı, toolbar) bir WinUI 3 (Windows
// App SDK) XAML island'ıdır: CabinetWClass >
// Microsoft.UI.Content.DesktopChildSiteBridge. Elemanlara XAML Diagnostics ile
// ulaşılır: InitializeXamlDiagnosticsEx (Microsoft.Internal.FrameworkUdk.dll)
// bu DLL'i bir TAP olarak yükler (DllGetClassObject → ExplorerTweaksTap::
// SetSite); TAP bir VisualTreeWatcher'ı bağlar (Advise) ve süreçteki her XAML
// ağacına eklenen her eleman, kendi UI thread'inde OnVisualTreeChange'e gelir.
//
// TAP / visual tree watcher iskeleti, m417z'nin "Windows 11 File Explorer
// Styler" Windhawk modundan (GPL-3.0) uyarlanmıştır:
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/windows-11-file-explorer-styler.wh.cpp
// Stil motoru alınmamıştır; yalnızca enjeksiyon/TAP/watcher kalıbı.
//
// Hedefler (Step 1 keşfi, Windows 11 26300):
// - Toolbar: FileExplorerExtensions.CommandBarControl(_Wave1) → Collapsed.
//   İçinde CommandBar#FileExplorerCommandBar ve
//   CommandBar#FileExplorerSecondaryCommandBar vardır. Island yüksekliği
//   Explorer'ca sabit hesaplanır; toolbar'ın boşluğu island yüksekliği kancasıyla
//   (XamlIslandViewAdapter::get_DesiredSizeInPhysicalPixels) geri alınır ve
//   FileExplorerExtensions.NavigationBarControl'e Grid.RowSpan=2,
//   Margin=0,0,0,1 verilir (Styler'ın NoCommandBar değerleri).
// - Tablar: TabView'ın satırı KORUNUR; title bar (caption düğmeleri ve sürükleme
//   alanı, Win32 TITLE_BAR_SCAFFOLDING_WINDOW_CLASS penceresi) bu satırın
//   üstünde durur. Satır kaldırılırsa o pencere adres satırının üstüne biner.
//   Bunun yerine satırın içi boşaltılır:
//   TabView > ... > Primitives.TabViewListView#TabListView → Collapsed ve
//   TabView.IsAddTabButtonVisible = false (AddButton). Satır boş bir title bar
//   şeridi olarak kalır. Boşalan TabView'ın Auto satırı küçülüp adres satırını
//   caption düğmelerinin altına çekmesin diye TabView'a title bar iskele
//   penceresinin yüksekliği (DIP) MinHeight olarak verilir (RT2).
// - Toolbar'ın boşluğunu geri alan island yükseklik kancası pencerenin ilk
//   düzeninden itibaren ölçekler (g_commandBarExpected); XAML başarısız olursa
//   ya da toolbar bulunamazsa beklenti düşer, toolbar kırpılmaz.
// Yalnızca bir FileExplorerExtensions.* atası olan TabView'lara dokunulur.

namespace wux = winrt::Microsoft::UI::Xaml;
using WinRtInspectable = winrt::Windows::Foundation::IInspectable;

// {74119944-260C-4862-B4A1-CD36EFF6B18B}
constexpr CLSID CLSID_ExplorerTweaksTap = {
    0x74119944,
    0x260c,
    0x4862,
    {0xb4, 0xa1, 0xcd, 0x36, 0xef, 0xf6, 0xb1, 0x8b}};

// Styler'ın NoCommandBar teması: island yüksekliği 136 birimlik varsayılanın
// 87'sine iner (toolbar satırı çıkar, tab ve adres satırları kalır).
constexpr int kFrameHeightDefault = 136;
constexpr int kFrameHeightNoCommandBar = 87;

enum class XamlKind { TabList, TabView, CommandBar, NavigationBar };

// Bir elemanın bir özelliğine yazdığımız yerel değer ve öncesindeki yerel değer
// (ReadLocalValue: UnsetValue, düz değer ya da BindingExpression).
struct XamlChange {
    winrt::weak_ref<wux::DependencyObject> target;
    wux::DependencyProperty property{nullptr};
    WinRtInspectable oldValue{nullptr};
};

struct XamlTarget {
    winrt::weak_ref<wux::FrameworkElement> element;
    XamlKind kind;
    // TabView: tablar gizlenmeden önce ölçülen satır yüksekliği (DIP), title
    // bar yüksekliği bulunamazsa MinHeight için yedek; bilinmiyorsa 0.
    double rowHeight = 0;
};

// Bir CommandBarControl şu anda gizli mi?
std::atomic<bool> g_commandBarCollapsed{false};
// Toolbar'ın gizlenmesi bekleniyor: XAML başarısız olana (ya da süre dolana)
// kadar island baştan toolbar'sız yükseklikte kurulur (ShouldScaleIsland).
std::atomic<bool> g_commandBarExpected{false};
// Island'ı eski yükseklikle kurulmuş pencere olabilir (mod açık pencerelerin
// üzerine yüklendi ya da beklenti düştü): toolbar gizlenince yeniden ölçülür.
std::atomic<bool> g_islandLayoutStale{false};

void NudgeExplorerLayouts();

void SetCommandBarCollapsed(bool collapsed) {
    if (!collapsed) {
        g_commandBarCollapsed.store(false);
    } else if (!g_commandBarCollapsed.exchange(true) &&
               g_islandLayoutStale.exchange(false)) {
        // Kanca artık ölçekliyor; açık pencereler yeniden ölçsün.
        NudgeExplorerLayouts();
    }
}

// XAML kurulamadı ya da toolbar bulunamadı: island normal yüksekliğine döner,
// toolbar kırpık kalmaz. Toolbar sonradan yine de gizlenirse
// SetCommandBarCollapsed pencereleri yeniden ölçtürür.
void DropCommandBarExpectation() {
    if (g_commandBarExpected.exchange(false) && !g_commandBarCollapsed.load() &&
        GetConfig()->settings.hideCommandBar) {
        Wh_Log(L"XAML: command bar not hidden; restoring the island height");
        g_islandLayoutStale.store(true);
        NudgeExplorerLayouts();
    }
}

// İzlenen adaylar ve yaptığımız değişiklikler. XAML'e dokunulurken (SetValue
// yeniden girişe yol açabilir) thread durumundan alınır (TakeTracking),
// işlenir ve geri konur (PutTracking).
struct XamlTracking {
    std::vector<XamlTarget> targets;  // izlenen adaylar (ayardan bağımsız)
    std::vector<XamlChange> changes;  // yaptığımız ve geri alınacak değişiklikler
};

// Bir XAML UI thread'inin durumu. İçerik yalnızca o thread'de okunur/yazılır;
// başka bir thread yalnızca sahibi çıkmış (ya da id'si yeniden kullanılmış)
// kayıtları haritadan düşürür ve bunu içeriğe dokunmadan, bilerek sızdırarak
// yapar: XAML nesneleri sahibi olmayan thread'de serbest bırakılmamalıdır.
// Harita yapısı g_collapsedMutex ile korunur.
struct XamlThreadState {
    unsigned long long created = 0;  // thread'in oluşturulma zamanı (FILETIME)
    // Kaydın oluşturulduğu mod oturumu (g_xamlGeneration). Sabitlenmiş bir
    // DLL yeniden açılınca önceki oturumdan sızdırılmış kayıtlar yok sayılır.
    unsigned generation = 0;
    XamlTracking tracking;
    // XAML Diagnostics'in bildirdiği elemanlara tuttuğu referansların bırakılma
    // kuyruğu (bkz. QueueDiagnosticsRelease).
    std::vector<InstanceHandle> pendingRelease;
    // Bu thread'de dispatcher yok: bırakma yapılamaz, kuyruğa alınmaz.
    bool releaseUnavailable = false;
    winrt::Microsoft::UI::Dispatching::DispatcherQueueTimer drainTimer{nullptr};
    winrt::event_token drainToken{};
};

std::mutex g_collapsedMutex;
// thread id → durum. Adı brief'teki g_collapsed; önceki Visibility (ve diğer
// yerel değerler) tracking.changes'te saklanır.
std::unordered_map<DWORD, std::unique_ptr<XamlThreadState>> g_collapsed;
// Bu thread'in g_collapsed'daki durumu (önbellek). Yalnızca sahibi thread
// kendi kaydını siler ve bunu sıfırlar.
thread_local XamlThreadState* t_xamlState = nullptr;
// Her Wh_ModInit'te artar (bkz. XamlThreadState::generation).
std::atomic<unsigned> g_xamlGeneration{0};

// Wh_ModUninit'te true olur: OnVisualTreeChange ve boşaltma zamanlayıcısı
// hiçbir şey yapmaz.
std::atomic<bool> g_xamlStopping{false};
// O anda mod kodunda çalışan XAML geri çağrısı sayısı (OnVisualTreeChange,
// boşaltma zamanlayıcısı). Boşaltmadan önce sıfıra inmesi beklenir.
std::atomic<int> g_xamlCallbacks{0};

struct XamlInFlight {
    XamlInFlight() { g_xamlCallbacks.fetch_add(1); }
    ~XamlInFlight() { g_xamlCallbacks.fetch_sub(1); }
    XamlInFlight(const XamlInFlight&) = delete;
    XamlInFlight& operator=(const XamlInFlight&) = delete;
};

unsigned long long FileTimeValue(const FILETIME& ft) {
    return (static_cast<unsigned long long>(ft.dwHighDateTime) << 32) |
           ft.dwLowDateTime;
}

unsigned long long CurrentThreadCreationTime() {
    FILETIME created, exited, kernel, user;
    if (!GetThreadTimes(GetCurrentThread(), &created, &exited, &kernel,
                        &user)) {
        return 0;
    }
    return FileTimeValue(created);
}

// threadId'deki kayıt sahipsiz mi (thread çıkmış ya da id başka bir thread'e
// geçmiş)?
bool IsXamlThreadStale(DWORD threadId, unsigned long long recorded) {
    HANDLE thread =
        OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, threadId);
    bool stillActive = false;
    unsigned long long created = 0;
    if (thread) {
        DWORD exitCode = 0;
        stillActive =
            GetExitCodeThread(thread, &exitCode) && exitCode == STILL_ACTIVE;
        FILETIME c, e, k, u;
        if (GetThreadTimes(thread, &c, &e, &k, &u)) {
            created = FileTimeValue(c);
        }
        CloseHandle(thread);
    }
    return IsThreadRecordStale(thread != nullptr, stillActive, created,
                               recorded);
}

// Sahipsiz bir kaydı içeriğine dokunmadan bırakır (bilerek sızdırılır).
void AbandonXamlState(std::unique_ptr<XamlThreadState> state) {
    (void)state.release();
}

// Sahibi çıkmış kayıtları düşürür; g_collapsedMutex altında çağrılır.
void PruneStaleXamlThreadsLocked() {
    DWORD self = GetCurrentThreadId();
    for (auto it = g_collapsed.begin(); it != g_collapsed.end();) {
        if (it->first != self && IsXamlThreadStale(it->first, it->second->created)) {
            AbandonXamlState(std::move(it->second));
            it = g_collapsed.erase(it);
        } else {
            ++it;
        }
    }
}

// Bu thread'in durumu; yoksa create ise oluşturulur (ve bu arada sahibi çıkmış
// kayıtlar düşürülür), değilse nullptr.
XamlThreadState* CurrentXamlState(bool create) {
    if (t_xamlState &&
        t_xamlState->generation != g_xamlGeneration.load()) {
        // Önceki oturumda ulaşılamadığı için sızdırılmış kayıt (bellek hâlâ
        // geçerli); artık haritada değildir, yok sayılır.
        t_xamlState = nullptr;
    }
    if (t_xamlState || !create) {
        return t_xamlState;
    }
    auto state = std::make_unique<XamlThreadState>();
    state->created = CurrentThreadCreationTime();
    state->generation = g_xamlGeneration.load();
    XamlThreadState* raw = state.get();
    std::lock_guard<std::mutex> lock(g_collapsedMutex);
    auto& slot = g_collapsed[GetCurrentThreadId()];
    if (slot) {
        // Bu id'nin önceki sahibi çıkmış (bu thread'in önbelleği boştu).
        AbandonXamlState(std::move(slot));
    }
    slot = std::move(state);
    PruneStaleXamlThreadsLocked();
    t_xamlState = raw;
    return raw;
}

// Bu thread'in kaydını haritadan çıkarıp bu thread'de yok eder.
void DestroyCurrentXamlState() {
    std::unique_ptr<XamlThreadState> owned;
    {
        std::lock_guard<std::mutex> lock(g_collapsedMutex);
        auto it = g_collapsed.find(GetCurrentThreadId());
        if (it != g_collapsed.end() && it->second.get() == t_xamlState) {
            owned = std::move(it->second);
            g_collapsed.erase(it);
        }
    }
    t_xamlState = nullptr;
    // owned burada, sahibi olan thread'de serbest kalır.
}

XamlTracking TakeTracking() {
    XamlThreadState* state = CurrentXamlState(false);
    return state ? std::exchange(state->tracking, {}) : XamlTracking{};
}

void PutTracking(XamlTracking tracking) {
    if (tracking.targets.empty() && tracking.changes.empty()) {
        return;
    }
    XamlThreadState* state = CurrentXamlState(true);
    // Arada (yeniden girişle) eklenenler daha yenidir; sona gelir.
    XamlTracking& slot = state->tracking;
    tracking.targets.insert(tracking.targets.end(),
                            std::make_move_iterator(slot.targets.begin()),
                            std::make_move_iterator(slot.targets.end()));
    tracking.changes.insert(tracking.changes.end(),
                            std::make_move_iterator(slot.changes.begin()),
                            std::make_move_iterator(slot.changes.end()));
    slot = std::move(tracking);
}

bool SameObject(const WinRtInspectable& a, const WinRtInspectable& b) {
    return a && b &&
           a.as<winrt::Windows::Foundation::IUnknown>() ==
               b.as<winrt::Windows::Foundation::IUnknown>();
}

bool HasThreadAccess(const wux::DependencyObject& obj) {
    auto queue = obj.DispatcherQueue();
    return queue && queue.HasThreadAccess();
}

XamlChange* FindChange(XamlTracking& state,
                       const wux::DependencyObject& obj,
                       const wux::DependencyProperty& dp) {
    for (XamlChange& change : state.changes) {
        if (change.property == dp && SameObject(change.target.get(), obj)) {
            return &change;
        }
    }
    return nullptr;
}

// dp'ye value yazar. Önceki yerel değer yalnızca ilk yazımda kaydedilir; böylece
// tekrar uygulamalar orijinali ezmez.
void SetLocal(XamlTracking& state,
              const wux::DependencyObject& obj,
              const wux::DependencyProperty& dp,
              const WinRtInspectable& value) {
    if (!FindChange(state, obj, dp)) {
        state.changes.push_back(
            {winrt::make_weak(obj), dp, obj.ReadLocalValue(dp)});
    }
    obj.SetValue(dp, value);
}

// Kaydedilen değişikliği geri alır. Eleman yaşamıyorsa ya da başka bir
// thread'e aitse dokunulmaz.
void RestoreChange(const XamlChange& change) {
    auto obj = change.target.get();
    if (!obj || !HasThreadAccess(obj)) {
        return;
    }
    const WinRtInspectable& old = change.oldValue;
    if (!old || old == wux::DependencyProperty::UnsetValue()) {
        obj.ClearValue(change.property);
    } else if (auto binding = old.try_as<wux::Data::BindingExpression>()) {
        auto element = obj.try_as<wux::FrameworkElement>();
        if (element && binding.ParentBinding()) {
            element.SetBinding(change.property, binding.ParentBinding());
        } else {
            obj.ClearValue(change.property);
        }
    } else {
        obj.SetValue(change.property, old);
    }
}

// obj.dp üzerindeki değişikliğimizi (varsa) geri alır ve kaydı siler.
void RestoreLocal(XamlTracking& state,
                  const wux::DependencyObject& obj,
                  const wux::DependencyProperty& dp) {
    for (auto it = state.changes.begin(); it != state.changes.end(); ++it) {
        if (it->property == dp && SameObject(it->target.get(), obj)) {
            XamlChange change = std::move(*it);
            state.changes.erase(it);
            RestoreChange(change);
            return;
        }
    }
}

// collapsed: Visibility=Collapsed yazılır (önceki değer g_collapsed'da
// saklanır); değilse önceki değer geri konur.
void SetCollapsed(XamlTracking& state,
                  const wux::FrameworkElement& el,
                  bool collapsed) {
    const auto& dp = wux::UIElement::VisibilityProperty();
    if (collapsed) {
        SetLocal(state, el, dp, winrt::box_value(wux::Visibility::Collapsed));
    } else {
        RestoreLocal(state, el, dp);
    }
}

// WinAppSDK WindowId → HWND (Microsoft.UI.Interop.h'deki
// GetWindowFromWindowId'in yaptığı gibi FrameworkUdk üzerinden). Bulunamazsa
// nullptr.
HWND WindowFromWindowId(winrt::Microsoft::UI::WindowId id) {
    using GetWindowFromWindowId_t =
        HRESULT(WINAPI*)(winrt::Microsoft::UI::WindowId, HWND*);
    HMODULE udk = GetModuleHandleW(L"Microsoft.Internal.FrameworkUdk.dll");
    auto fn = udk ? reinterpret_cast<GetWindowFromWindowId_t>(GetProcAddress(
                        udk, "Windowing_GetWindowFromWindowId"))
                  : nullptr;
    HWND hwnd = nullptr;
    if (!fn || FAILED(fn(id, &hwnd))) {
        return nullptr;
    }
    return hwnd;
}

BOOL CALLBACK FindThreadCabinetProc(HWND hwnd, LPARAM lParam) {
    if (HasClassName(hwnd, L"CabinetWClass")) {
        *reinterpret_cast<HWND*>(lParam) = hwnd;
        return FALSE;
    }
    return TRUE;
}

// Elemanın Explorer penceresindeki title bar iskele penceresinin
// (TITLE_BAR_SCAFFOLDING_WINDOW_CLASS: caption düğmeleri + sürükleme alanı)
// yüksekliği, DIP cinsinden; bulunamazsa 0. Elemanın UI thread'inde çağrılır.
double TitleBarHeightDips(const wux::FrameworkElement& el) {
    HWND cabinet = nullptr;
    double scale = 0;
    try {
        if (auto root = el.XamlRoot()) {
            scale = root.RasterizationScale();
            if (auto env = root.ContentIslandEnvironment()) {
                if (HWND hwnd = WindowFromWindowId(env.AppWindowId())) {
                    cabinet = GetAncestor(hwnd, GA_ROOT);
                }
            }
        }
    } catch (...) {
        // XamlRoot henüz yok ya da arayüz desteklenmiyor: aşağıdaki yola düş.
    }
    if (!HasClassName(cabinet, L"CabinetWClass")) {
        // Her Explorer penceresinin kendi UI thread'i vardır.
        cabinet = nullptr;
        EnumThreadWindows(GetCurrentThreadId(), FindThreadCabinetProc,
                          reinterpret_cast<LPARAM>(&cabinet));
    }
    if (!cabinet) {
        return 0;
    }
    if (scale <= 0) {
        scale = GetDpiForWindow(cabinet) / 96.0;
    }
    HWND scaffold = FindWindowExW(cabinet, nullptr,
                                  L"TITLE_BAR_SCAFFOLDING_WINDOW_CLASS", nullptr);
    RECT rc;
    if (!scaffold || scale <= 0 || !GetWindowRect(scaffold, &rc) ||
        rc.bottom <= rc.top) {
        return 0;
    }
    return std::ceil((rc.bottom - rc.top) / scale);
}

// Tablar gizliyken TabView'ın satırı title bar yüksekliğini korur (RT2):
// içi boşalınca Auto satır küçülür ve adres satırı caption düğmelerinin altına
// kayar. Yükseklik title bar iskele penceresinden, o yoksa tablar gizlenmeden
// önce ölçülen satır yüksekliğinden alınır.
void ApplyTabRowHeight(XamlTracking& state,
                       XamlTarget& target,
                       const wux::FrameworkElement& el,
                       bool hideTabs) {
    const auto& dp = wux::FrameworkElement::MinHeightProperty();
    if (!hideTabs) {
        RestoreLocal(state, el, dp);
        return;
    }
    if (!FindChange(state, el, dp)) {
        double measured = el.ActualHeight();
        if (measured > 0) {
            target.rowHeight = measured;
        }
    }
    double height = TitleBarHeightDips(el);
    if (height <= 0) {
        height = target.rowHeight;
    }
    if (height <= 0) {
        // Bir sonraki TabListView bildiriminde (ya da ayar değişince) yeniden
        // denenir.
        Wh_Log(L"XAML: tab row height not known yet");
        return;
    }
    SetLocal(state, el, dp, winrt::box_value(height));
}

// Elemanı geçerli ayarlara getirir (gizler ya da geri alır).
void ApplyXamlTarget(XamlTracking& state,
                     XamlTarget& target,
                     const wux::FrameworkElement& el,
                     const Settings& s) {
    switch (target.kind) {
        case XamlKind::TabList:
            SetCollapsed(state, el, s.hideTabs);
            break;
        case XamlKind::TabView: {
            const auto& dp =
                wux::Controls::TabView::IsAddTabButtonVisibleProperty();
            if (s.hideTabs) {
                SetLocal(state, el, dp, winrt::box_value(false));
            } else {
                RestoreLocal(state, el, dp);
            }
            ApplyTabRowHeight(state, target, el, s.hideTabs);
            break;
        }
        case XamlKind::CommandBar:
            SetCollapsed(state, el, s.hideCommandBar);
            SetCommandBarCollapsed(s.hideCommandBar);
            break;
        case XamlKind::NavigationBar: {
            const auto& rowSpan = wux::Controls::Grid::RowSpanProperty();
            const auto& margin = wux::FrameworkElement::MarginProperty();
            if (s.hideCommandBar) {
                SetLocal(state, el, rowSpan, winrt::box_value(2));
                SetLocal(state, el, margin,
                         winrt::box_value(wux::Thickness{0, 0, 0, 1}));
            } else {
                RestoreLocal(state, el, rowSpan);
                RestoreLocal(state, el, margin);
            }
            break;
        }
    }
}

void PruneDeadXaml(XamlTracking& state) {
    std::erase_if(state.targets,
                  [](const XamlTarget& t) { return !t.element.get(); });
    std::erase_if(state.changes,
                  [](const XamlChange& c) { return !c.target.get(); });
}

// Yalnızca ilgilendiğimiz tipler; tip ve x:Name OnVisualTreeChange'ten gelir.
std::optional<XamlKind> ClassifyXamlElement(std::wstring_view type,
                                            std::wstring_view name) {
    if (type == L"Microsoft.UI.Xaml.Controls.Primitives.TabViewListView" &&
        name == L"TabListView") {
        return XamlKind::TabList;
    }
    if (type == L"Microsoft.UI.Xaml.Controls.TabView") {
        return XamlKind::TabView;
    }
    if (type == L"FileExplorerExtensions.CommandBarControl" ||
        type == L"FileExplorerExtensions.CommandBarControl_Wave1") {
        return XamlKind::CommandBar;
    }
    if (type == L"FileExplorerExtensions.NavigationBarControl") {
        return XamlKind::NavigationBar;
    }
    return std::nullopt;
}

// Görsel ağaçta FileExplorerExtensions.* tipinde bir ata var mı? Explorer
// dışındaki (ör. başka bir XAML penceresindeki) TabView'lara dokunulmaz.
bool HasExplorerAncestor(wux::DependencyObject obj) {
    for (int depth = 0; depth < 32; depth++) {
        obj = wux::Media::VisualTreeHelper::GetParent(obj);
        if (!obj) {
            return false;
        }
        if (std::wstring_view(winrt::get_class_name(obj))
                .starts_with(L"FileExplorerExtensions.")) {
            return true;
        }
    }
    return false;
}

// OnVisualTreeChange'ten (elemanın UI thread'inde) çağrılır.
void OnXamlTargetAdded(const wux::FrameworkElement& el, XamlKind kind) {
    if (!HasThreadAccess(el)) {
        Wh_Log(L"XAML: element reported off its UI thread; skipped");
        return;
    }
    if ((kind == XamlKind::TabList || kind == XamlKind::TabView) &&
        !HasExplorerAncestor(el)) {
        return;
    }
    XamlTracking tracking = TakeTracking();
    if (tracking.targets.size() >= 32) {
        PruneDeadXaml(tracking);
    }
    auto config = GetConfig();
    tracking.targets.push_back({winrt::make_weak(el), kind});
    try {
        ApplyXamlTarget(tracking, tracking.targets.back(), el,
                        config->settings);
    } catch (...) {
        Wh_Log(L"XAML: applying to %s failed (0x%08X)",
               winrt::get_class_name(el).c_str(),
               static_cast<unsigned>(winrt::to_hresult()));
    }
    if (kind == XamlKind::TabList) {
        // TabView kendisinden önce bildirilir; o anda XamlRoot ya da title bar
        // penceresi henüz yoksa satır yüksekliği şimdi yeniden denenir.
        for (XamlTarget& target : tracking.targets) {
            if (target.kind != XamlKind::TabView) {
                continue;
            }
            auto tabView = target.element.get();
            if (!tabView) {
                continue;
            }
            try {
                ApplyTabRowHeight(tracking, target, tabView,
                                  config->settings.hideTabs);
            } catch (...) {
                Wh_Log(L"XAML: tab row height failed (0x%08X)",
                       static_cast<unsigned>(winrt::to_hresult()));
            }
        }
    }
    Wh_Log(L"XAML: tracking %s (thread %u)", winrt::get_class_name(el).c_str(),
           GetCurrentThreadId());
    PutTracking(std::move(tracking));
}

// Bu thread'in izlenen elemanlarını geçerli ayarlara getirir. Elemanların UI
// thread'inde çağrılır.
void ReapplyXamlForCurrentThread() {
    XamlTracking tracking = TakeTracking();
    PruneDeadXaml(tracking);
    auto config = GetConfig();
    for (XamlTarget& target : tracking.targets) {
        auto el = target.element.get();
        if (!el) {
            continue;
        }
        try {
            ApplyXamlTarget(tracking, target, el, config->settings);
        } catch (...) {
            Wh_Log(L"XAML: reapply failed (0x%08X)",
                   static_cast<unsigned>(winrt::to_hresult()));
        }
    }
    PutTracking(std::move(tracking));
}

// ----- Releasing XAML Diagnostics' element references -----
// m417z'nin File Explorer Styler'ından uyarlanmıştır (GPL-3.0). XAML
// Diagnostics bildirdiği her elemanı bir çalışma zamanı nesnesiyle tutar ve
// ancak eleman "kaldırıldı" diye bildirilince bırakır. Bütünüyle atılan bir
// ağaç (ör. kapanan bir pencerenin island'ı) hiç parçalanmadığı için hiç
// kaldırma bildirmez; tutulan referanslar ağacın yok olmasını engeller ve
// Explorer açık kaldıkça bellek büyür. Bu yüzden bildirilen her eleman (ve bir
// eleman bildirilince nesnesi yeniden oluşturulan üst elemanı) kuyruğa alınır
// ve IXamlDiagnosticsTestHooks::UnregisterInstance ile geri verilir.
// Bizim izlediğimiz elemanlar kendi weak_ref'lerimizle tutulur; diagnostics
// referansı bırakılsa da yaşamları Explorer'a bağlıdır.
//
// Bildirimler XAML'in kendi Enter/Leave yürüyüşlerinin içinden gelir; orada
// referans bırakmak, yürüyüşün hâlâ ziyaret ettiği bir elemanı yok edebilir.
// Bu yüzden kuyruk, bildirim dalgası durulduktan sonra thread'in
// dispatcher'ındaki tek atımlık bir zamanlayıcıyla boşaltılır: her kuyruğa
// eklemede zamanlayıcı kDiagnosticsQuietMs ile yeniden başlatılır (debounce),
// son bildirimden kDiagnosticsQuietMs sonra Tick kuyruğu boşaltır. Böylece
// sessizleşen bir thread'in son dalgası da bırakılır. Dispatcher öğesi yerine
// zamanlayıcı kullanılır, çünkü mod kaldırılırken durdurulabilir.

// XamlDiagnostics bu arayüzü de uygular; xamlom.h bildirmez.
static constexpr GUID IID_IXamlDiagnosticsTestHooks = {
    0x735941a2,
    0x3ee3,
    0x495a,
    {0x8d, 0xa9, 0x97, 0x26, 0x27, 0x00, 0x30, 0x75}};

struct IXamlDiagnosticsTestHooks : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE
    UnregisterInstance(InstanceHandle handle) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    TryGetDispatcherQueueForObject(InstanceHandle handle,
                                   void** dispatcherQueue) = 0;
};

// Bir ağaç kurulurken gelen bildirim dalgasını beklemeye yetecek kadar.
constexpr auto kDiagnosticsQuietMs = std::chrono::milliseconds{200};

void DrainDiagnosticsReleases();

// Elemanı bırakma kuyruğuna alır ve boşaltma zamanlayıcısını yeniden başlatır
// (son bildirimden kDiagnosticsQuietMs sonra boşaltılır). Bildirimin içinden
// (elemanın UI thread'inde) çağrılır.
void QueueDiagnosticsRelease(XamlThreadState& state, InstanceHandle handle) {
    if (!handle || state.releaseUnavailable) {
        return;
    }
    state.pendingRelease.push_back(handle);
    try {
        if (!state.drainTimer) {
            auto queue = winrt::Microsoft::UI::Dispatching::DispatcherQueue::
                GetForCurrentThread();
            if (!queue) {
                // Buradan (yürüyüşün içinden) bırakmak güvenli değil; elemanlar
                // tutulmaya devam eder.
                Wh_Log(L"XAML: no dispatcher queue on thread %u; elements stay "
                       L"held",
                       GetCurrentThreadId());
                state.releaseUnavailable = true;
                state.pendingRelease.clear();
                return;
            }
            state.drainTimer = queue.CreateTimer();
            state.drainTimer.IsRepeating(false);
            state.drainTimer.Interval(kDiagnosticsQuietMs);
            state.drainToken = state.drainTimer.Tick(
                [](const winrt::Microsoft::UI::Dispatching::
                       DispatcherQueueTimer&,
                   const WinRtInspectable&) { DrainDiagnosticsReleases(); });
        }
        // Çalışan bir zamanlayıcıda Start süreyi baştan başlatır; Stop bunu
        // açıkça garanti eder.
        state.drainTimer.Stop();
        state.drainTimer.Start();
    } catch (...) {
        Wh_Log(L"XAML: arming the release drain failed (0x%08X)",
               static_cast<unsigned>(winrt::to_hresult()));
    }
}

// Zamanlayıcıyı durdurur, Tick işleyicisini kaldırır ve kuyruğu (bırakmadan)
// atar; kuyruktakiler diagnostics'te tutulu kalır. Sahibi thread'de çağrılır.
void StopDiagnosticsReleases(XamlThreadState& state) {
    try {
        if (state.drainTimer) {
            state.drainTimer.Stop();
            state.drainTimer.Tick(state.drainToken);
            state.drainTimer = nullptr;
        }
    } catch (...) {
        Wh_Log(L"XAML: stopping the release drain failed (0x%08X)",
               static_cast<unsigned>(winrt::to_hresult()));
    }
    state.pendingRelease.clear();
}

// Bu thread'deki bütün değişiklikleri (ters sırayla) geri alır, boşaltma
// zamanlayıcısını durdurur ve durumu bu thread'de serbest bırakır.
// Elemanların UI thread'inde çağrılır.
void RestoreXamlForCurrentThread() {
    XamlThreadState* state = CurrentXamlState(false);
    if (!state) {
        return;
    }
    StopDiagnosticsReleases(*state);
    XamlTracking tracking = std::exchange(state->tracking, {});
    for (auto it = tracking.changes.rbegin(); it != tracking.changes.rend();
         ++it) {
        try {
            RestoreChange(*it);
        } catch (...) {
            Wh_Log(L"XAML: restore failed (0x%08X)",
                   static_cast<unsigned>(winrt::to_hresult()));
        }
    }
    DestroyCurrentXamlState();
}

struct ThreadWindowSearch {
    DWORD threadId;
    HWND found;
};

BOOL CALLBACK FindThreadChildProc(HWND hwnd, LPARAM lParam) {
    auto* search = reinterpret_cast<ThreadWindowSearch*>(lParam);
    if (GetWindowThreadProcessId(hwnd, nullptr) == search->threadId) {
        search->found = hwnd;
        return FALSE;
    }
    return TRUE;
}

BOOL CALLBACK FindThreadTopLevelProc(HWND hwnd, LPARAM lParam) {
    auto* search = reinterpret_cast<ThreadWindowSearch*>(lParam);
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId()) {
        EnumChildWindows(hwnd, FindThreadChildProc, lParam);
    }
    return search->found ? FALSE : TRUE;
}

BOOL CALLBACK FirstThreadWindowProc(HWND hwnd, LPARAM lParam) {
    reinterpret_cast<ThreadWindowSearch*>(lParam)->found = hwnd;
    return FALSE;
}

// threadId'ye ait bir pencere (RunOnWindowThread için): önce üst düzey
// pencereler, yoksa bu süreçteki pencerelerin çocukları.
HWND FindWindowOnThread(DWORD threadId) {
    ThreadWindowSearch search{threadId, nullptr};
    EnumThreadWindows(threadId, FirstThreadWindowProc,
                      reinterpret_cast<LPARAM>(&search));
    if (!search.found) {
        EnumWindows(FindThreadTopLevelProc, reinterpret_cast<LPARAM>(&search));
    }
    return search.found;
}

// threadId'nin kaydı hâlâ created ile oluşturulmuş kayıtsa ve sahibi çıkmışsa
// kaydı sessizce düşürür (içeriği sızdırılır). Düşürüldüyse true.
bool DropXamlThreadIfStale(DWORD threadId, unsigned long long created) {
    if (!IsXamlThreadStale(threadId, created)) {
        return false;
    }
    std::lock_guard<std::mutex> lock(g_collapsedMutex);
    auto it = g_collapsed.find(threadId);
    if (it != g_collapsed.end() && it->second->created == created) {
        AbandonXamlState(std::move(it->second));
        g_collapsed.erase(it);
    }
    return true;
}

// fn'i XAML durumu olan her canlı UI thread'inde çalıştırır (kilit
// tutulmadan). Sahibi çıkmış kayıtlar sessizce düşürülür ve sayılmaz.
// Canlı ama ulaşılamayan thread sayısını döner.
int RunOnXamlThreads(void (*fn)()) {
    std::vector<std::pair<DWORD, unsigned long long>> threads;
    {
        std::lock_guard<std::mutex> lock(g_collapsedMutex);
        for (const auto& entry : g_collapsed) {
            threads.emplace_back(entry.first, entry.second->created);
        }
    }
    int unreachable = 0;
    for (const auto& [threadId, created] : threads) {
        if (DropXamlThreadIfStale(threadId, created)) {
            continue;
        }
        HWND hwnd = FindWindowOnThread(threadId);
        if (!hwnd || !RunOnWindowThread(hwnd, fn)) {
            // Thread arada çıkmış olabilir; o durumda kayıt sessizce düşer.
            if (DropXamlThreadIfStale(threadId, created)) {
                continue;
            }
            Wh_Log(L"XAML: could not reach UI thread %u", threadId);
            unreachable++;
        }
    }
    return unreachable;
}

void ReapplyXaml() {
    RunOnXamlThreads(ReapplyXamlForCurrentThread);
}

// Bütün XAML değişikliklerini sahibi olan UI thread'lerinde geri alır ve
// boşaltma zamanlayıcılarını durdurur (mod kaldırılırken). Canlı ama
// ulaşılamayan thread'lerin durumu bilerek sızdırılır: XAML nesneleri sahibi
// olmayan thread'de serbest bırakılmamalı ve DLL boşaltılırken statik yıkıcıda
// kalmamalıdır.
void RestoreXaml() {
    g_commandBarCollapsed.store(false);
    RunOnXamlThreads(RestoreXamlForCurrentThread);
    size_t unreachable = 0;
    {
        std::lock_guard<std::mutex> lock(g_collapsedMutex);
        unreachable = g_collapsed.size();
        for (auto& entry : g_collapsed) {
            AbandonXamlState(std::move(entry.second));
        }
        g_collapsed.clear();
    }
    if (unreachable) {
        // Bu thread'lerin elemanları gizli kalır ve boşaltma zamanlayıcılarının
        // Tick işleyicisi mod koduna işaret etmeye devam eder.
        Wh_Log(L"XAML: %zu live UI thread(s) not restored", unreachable);
        PinModule(L"XAML: unreachable UI threads keep callbacks into the mod");
    }
}

// ----- TAP and visual tree watcher -----

HMODULE GetCurrentModuleHandle() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&GetCurrentModuleHandle),
                       &module);
    return module;
}

class VisualTreeWatcher
    : public winrt::implements<VisualTreeWatcher,
                               IVisualTreeServiceCallback2,
                               winrt::non_agile> {
   public:
    explicit VisualTreeWatcher(winrt::com_ptr<IXamlDiagnostics> diag)
        : m_diag(std::move(diag)) {
        HRESULT hr = m_diag->QueryInterface(IID_IXamlDiagnosticsTestHooks,
                                            m_testHooks.put_void());
        if (FAILED(hr)) {
            Wh_Log(L"XAML: IXamlDiagnosticsTestHooks unavailable (0x%08X); "
                   L"reported elements stay held by the diagnostics",
                   static_cast<unsigned>(hr));
            m_testHooks = nullptr;
        }
    }

    HRESULT Advise() {
        HRESULT hr =
            m_diag.as<IVisualTreeService3>()->AdviseVisualTreeChange(this);
        if (SUCCEEDED(hr)) {
            m_advised.store(true);
        }
        return hr;
    }

    HRESULT Unadvise() {
        if (!m_advised.exchange(false)) {
            return S_FALSE;
        }
        return m_diag.as<IVisualTreeService3>()->UnadviseVisualTreeChange(
            this);
    }

    winrt::com_ptr<IXamlDiagnosticsTestHooks> TestHooks() const {
        return m_testHooks;
    }

    HRESULT STDMETHODCALLTYPE
    OnVisualTreeChange(ParentChildRelation relation,
                       VisualElement element,
                       VisualMutationType mutationType) override {
        XamlInFlight inFlight;
        if (g_xamlStopping.load()) {
            return S_OK;
        }
        if (m_testHooks) {
            // Bu bildirimin elemanını (ve eklemede, nesnesi yeniden oluşan üst
            // elemanı) diagnostics'e geri vermek üzere kuyruğa al; dalga
            // durulunca boşaltılır.
            if (XamlThreadState* state = CurrentXamlState(true)) {
                QueueDiagnosticsRelease(*state, element.Handle);
                if (mutationType == Add) {
                    QueueDiagnosticsRelease(*state, relation.Parent);
                }
            }
        }
        if (mutationType != Add) {
            return S_OK;
        }
        std::wstring_view type = element.Type ? element.Type : L"";
        std::wstring_view name = element.Name ? element.Name : L"";
        std::optional<XamlKind> kind = ClassifyXamlElement(type, name);
        if (!kind) {
            return S_OK;
        }
        try {
            WinRtInspectable inspectable;
            winrt::check_hresult(m_diag->GetIInspectableFromHandle(
                element.Handle,
                reinterpret_cast<::IInspectable**>(
                    winrt::put_abi(inspectable))));
            if (auto el = inspectable.try_as<wux::FrameworkElement>()) {
                OnXamlTargetAdded(el, *kind);
            }
        } catch (...) {
            Wh_Log(L"XAML: OnVisualTreeChange(%.*s) failed (0x%08X)",
                   static_cast<int>(type.size()), type.data(),
                   static_cast<unsigned>(winrt::to_hresult()));
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle,
                                                    VisualElementState,
                                                    LPCWSTR) override {
        return S_OK;
    }

   private:
    winrt::com_ptr<IXamlDiagnostics> m_diag;
    winrt::com_ptr<IXamlDiagnosticsTestHooks> m_testHooks;
    std::atomic<bool> m_advised{false};
};

std::mutex g_watcherMutex;
winrt::com_ptr<VisualTreeWatcher> g_watcher;

// Boşaltma zamanlayıcısının Tick'i: bu thread'in kuyruğunu (tekrarsız)
// diagnostics'e geri verir. Dispatcher'dan, XAML yürüyüşünün dışında çalışır.
void DrainDiagnosticsReleases() {
    XamlInFlight inFlight;
    XamlThreadState* state = CurrentXamlState(false);
    if (!state) {
        return;
    }
    std::vector<InstanceHandle> pending = std::exchange(state->pendingRelease, {});
    if (g_xamlStopping.load() || pending.empty()) {
        return;
    }
    winrt::com_ptr<IXamlDiagnosticsTestHooks> hooks;
    {
        std::lock_guard<std::mutex> lock(g_watcherMutex);
        if (g_watcher) {
            hooks = g_watcher->TestHooks();
        }
    }
    if (!hooks) {
        return;
    }
    SortUnique(pending);
    size_t failed = 0;
    HRESULT lastError = S_OK;
    for (InstanceHandle handle : pending) {
        HRESULT hr = hooks->UnregisterInstance(handle);
        if (FAILED(hr)) {
            failed++;
            lastError = hr;
        }
    }
    if (failed) {
        Wh_Log(L"XAML: UnregisterInstance failed for %zu of %zu (0x%08X)",
               failed, pending.size(), static_cast<unsigned>(lastError));
    }
}

// Bu DLL'in koduyla çalışan yardımcı thread'ler (advise ve enjeksiyon).
// Boşaltmadan önce hepsinin bitmesi beklenir.
std::vector<HANDLE> g_workerThreads;

// Biten thread tutamaçlarını kapatır; g_watcherMutex altında çağrılır.
void PruneFinishedWorkersLocked() {
    std::erase_if(g_workerThreads, [](HANDLE thread) {
        if (WaitForSingleObject(thread, 0) == WAIT_OBJECT_0) {
            CloseHandle(thread);
            return true;
        }
        return false;
    });
}

// Yardımcı thread'i oluşturur, kaydeder ve başlatır. Durdurma (StopXaml)
// başladıysa hiç oluşturmaz ve false döner: g_xamlStopping g_watcherMutex
// altında yazılır ve burada aynı kilit altında okunur, böylece StopXaml'ın
// beklediği listeye girmeyen bir thread mod kodunu çalıştıramaz.
bool StartWorker(LPTHREAD_START_ROUTINE proc, void* param) {
    HANDLE thread = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_watcherMutex);
        if (g_xamlStopping.load()) {
            return false;
        }
        thread = CreateThread(nullptr, 0, proc, param, CREATE_SUSPENDED,
                              nullptr);
        if (!thread) {
            Wh_Log(L"XAML: CreateThread failed (%u)", GetLastError());
            return false;
        }
        PruneFinishedWorkersLocked();
        g_workerThreads.push_back(thread);
    }
    ResumeThread(thread);
    return true;
}

// Wh_ModBeforeUninit'te sinyallenir: yardımcı thread'ler beklemeyi bırakır.
HANDLE g_stopEvent = nullptr;
// İzleme başladıktan sonra toolbar'ın gizlenmesi için tanınan süre.
constexpr DWORD kCommandBarTimeoutMs = 5000;

DWORD WINAPI AdviseThreadProc(LPVOID param) {
    // Styler'daki gibi: AdviseVisualTreeChange SetSite'ın thread'inde
    // çağrılırsa bazen takılıyor; ayrı bir thread'de çağrılır.
    std::unique_ptr<winrt::com_ptr<VisualTreeWatcher>> watcher(
        static_cast<winrt::com_ptr<VisualTreeWatcher>*>(param));
    if (g_xamlStopping.load()) {
        return 0;
    }
    HRESULT hr = (*watcher)->Advise();
    Wh_Log(L"XAML: AdviseVisualTreeChange: 0x%08X",
           static_cast<unsigned>(hr));
    if (SUCCEEDED(hr) &&
        WaitForSingleObject(g_stopEvent, kCommandBarTimeoutMs) !=
            WAIT_TIMEOUT) {
        return 0;  // mod kaldırılıyor
    }
    // Toolbar bu süre içinde gizlendiyse hiçbir şey yapmaz.
    DropCommandBarExpectation();
    return 0;
}

void StartWatcher(const winrt::com_ptr<IUnknown>& site) {
    auto watcher =
        winrt::make_self<VisualTreeWatcher>(site.as<IXamlDiagnostics>());
    winrt::com_ptr<VisualTreeWatcher> old;
    {
        std::lock_guard<std::mutex> lock(g_watcherMutex);
        if (g_xamlStopping.load()) {
            return;
        }
        old = std::exchange(g_watcher, watcher);
    }
    // Unadvise XAML Diagnostics'e çağrı yapar; kilit dışında.
    if (old) {
        Wh_Log(L"XAML: replacing an existing watcher");
        old->Unadvise();
    }
    auto* param = new winrt::com_ptr<VisualTreeWatcher>(watcher);
    if (!StartWorker(AdviseThreadProc, param)) {
        // Durdurma başladı; g_watcher'ı StopXaml alır (Advise edilmemiş).
        delete param;
    }
}

class ExplorerTweaksTap
    : public winrt::implements<ExplorerTweaksTap,
                               IObjectWithSite,
                               winrt::non_agile> {
   public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* site) noexcept override try {
        m_site.copy_from(site);
        if (!m_site) {
            return S_OK;
        }
        if (g_unloading.load() || g_xamlStopping.load()) {
            // Mod kaldırılıyor: InitializeXamlDiagnosticsEx'in LoadLibrary
            // referansı bırakılmaz; DLL bu TAP nesnesi yaşadıkça yüklü kalır
            // (boşaltılmış koda geri çağrı yapılmaz).
            return S_OK;
        }
        if (!m_moduleRefReleased) {
            // InitializeXamlDiagnosticsEx bu DLL'i LoadLibrary ile bir kez daha
            // yükledi; o referans bırakılır ki Windhawk modu boşaltabilsin.
            m_moduleRefReleased = true;
            FreeLibrary(GetCurrentModuleHandle());
        }
        StartWatcher(m_site);
        return S_OK;
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"XAML: SetSite failed (0x%08X)", static_cast<unsigned>(hr));
        return hr;
    }

    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid,
                                      void** ppvSite) noexcept override {
        if (!ppvSite) {
            return E_POINTER;
        }
        *ppvSite = nullptr;
        if (!m_site) {
            return E_FAIL;
        }
        return m_site->QueryInterface(riid, ppvSite);
    }

   private:
    winrt::com_ptr<IUnknown> m_site;
    bool m_moduleRefReleased = false;
};

template <typename T>
struct SimpleFactory
    : winrt::implements<SimpleFactory<T>, IClassFactory, winrt::non_agile> {
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* outer,
                                             REFIID riid,
                                             void** ppv) noexcept override try {
        if (!ppv) {
            return E_POINTER;
        }
        *ppv = nullptr;
        if (outer) {
            return CLASS_E_NOAGGREGATION;
        }
        return winrt::make<T>().as(riid, ppv);
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE LockServer(BOOL) noexcept override {
        return S_OK;
    }
};

// XAML Diagnostics TAP'ı bu fonksiyonla oluşturur (dışa aktarılır).
STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) try {
    if (!ppv) {
        return E_POINTER;
    }
    *ppv = nullptr;
    if (rclsid != CLSID_ExplorerTweaksTap) {
        return CLASS_E_CLASSNOTAVAILABLE;
    }
    return winrt::make<SimpleFactory<ExplorerTweaksTap>>().as(riid, ppv);
} catch (...) {
    return winrt::to_hresult();
}

// DLL'in ömrünü Windhawk yönetir; COM boşaltmaz.
STDAPI DllCanUnloadNow() {
    return S_FALSE;
}

// Bağlayıcı (lld, --export-all-symbols ile bile) Dll* COM giriş noktalarını
// otomatik dışa aktarmaz; açıkça dışa aktarılır. XAML Diagnostics TAP'ı
// GetProcAddress(DllGetClassObject) ile bulur.
__attribute__((used, section(".drectve"))) static const char kComExports[] =
    " -export:DllGetClassObject -export:DllCanUnloadNow";

// ----- Injection -----

enum TapState : int { kTapIdle, kTapInjecting, kTapInjected };
std::atomic<int> g_tapState{kTapIdle};

// Island kurulana kadar sık yoklanır: enjeksiyon ne kadar erken olursa tab ve
// toolbar o kadar az görünür. Başarısız bir enjeksiyon daha seyrek denenir.
constexpr DWORD kInjectTimeoutMs = 10000;
constexpr DWORD kInjectPollMs = 50;
constexpr DWORD kInjectRetryMs = 500;

BOOL CALLBACK FindExplorerXamlProc(HWND hwnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId() && HasClassName(hwnd, L"CabinetWClass")) {
        auto* result = reinterpret_cast<int*>(lParam);
        *result |= 1;
        if (FindWindowExW(hwnd, nullptr,
                          L"Microsoft.UI.Content.DesktopChildSiteBridge",
                          nullptr)) {
            *result |= 2;
        }
    }
    return TRUE;
}

// Bu süreçte Explorer penceresi var mı (bit 0) ve en az birinin XAML island'ı
// kurulmuş mu (bit 1)?
int ScanExplorerWindows() {
    int result = 0;
    EnumWindows(FindExplorerXamlProc, reinterpret_cast<LPARAM>(&result));
    return result;
}

using InitializeXamlDiagnosticsEx_t = decltype(&InitializeXamlDiagnosticsEx);

// WinUI 3 XAML Diagnostics'i başlatır; TAP'ı (bu DLL) yükler. Bağlantı adı
// önceki yüklemelerde (ör. mod yeniden açıldı) kullanıldıysa ERROR_NOT_FOUND
// döner; sıradaki ad denenir.
HRESULT InjectTap() {
    HMODULE udk = GetModuleHandleW(L"Microsoft.Internal.FrameworkUdk.dll");
    if (!udk) {
        return HRESULT_FROM_WIN32(ERROR_MOD_NOT_FOUND);
    }
    auto initialize = reinterpret_cast<InitializeXamlDiagnosticsEx_t>(
        GetProcAddress(udk, "InitializeXamlDiagnosticsEx"));
    if (!initialize) {
        return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
    }
    wchar_t location[MAX_PATH];
    DWORD len = GetModuleFileNameW(GetCurrentModuleHandle(), location,
                                   ARRAYSIZE(location));
    if (len == 0 || len >= ARRAYSIZE(location)) {
        return E_UNEXPECTED;
    }
    HRESULT hr = E_FAIL;
    for (int i = 1; i <= 10000; i++) {
        wchar_t connection[64];
        StringCchPrintfW(connection, ARRAYSIZE(connection),
                         L"WinUIVisualDiagConnection%d", i);
        hr = initialize(connection, GetCurrentProcessId(), L"", location,
                        CLSID_ExplorerTweaksTap, nullptr);
        if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND)) {
            break;
        }
    }
    return hr;
}

// XAML island hazır olana kadar (en fazla ~10 sn) bekler ve TAP'ı bir kez
// enjekte eder. Başaramazsa durum kTapIdle'a döner; sonraki Explorer penceresi
// yeniden dener.
DWORD WINAPI InjectThreadProc(LPVOID) {
    const unsigned long long start = GetTickCount64();
    DWORD wait = 0;
    bool stopped = false;
    while (GetTickCount64() - start < kInjectTimeoutMs) {
        if (WaitForSingleObject(g_stopEvent, wait) != WAIT_TIMEOUT) {
            stopped = true;
            break;
        }
        wait = kInjectPollMs;
        if (!(ScanExplorerWindows() & 2) ||
            !GetModuleHandleW(L"Microsoft.Internal.FrameworkUdk.dll")) {
            continue;  // XAML henüz yok
        }
        HRESULT hr = InjectTap();
        Wh_Log(L"XAML: InitializeXamlDiagnosticsEx: 0x%08X",
               static_cast<unsigned>(hr));
        if (SUCCEEDED(hr)) {
            g_tapState.store(kTapInjected);
            return 0;
        }
        wait = kInjectRetryMs;
    }
    g_tapState.store(kTapIdle);
    // Pencere yoksa (hemen kapandı) kırpılacak toolbar da yoktur.
    if (!stopped && (ScanExplorerWindows() & 1)) {
        DropCommandBarExpectation();
    }
    return 0;
}

// Tab ya da toolbar gizleme açıksa ve süreç başına daha önce yapılmadıysa
// enjeksiyonu (ayrı bir thread'de) başlatır. Bloklamaz.
void RequestTapInjection() {
    if (g_unloading.load() || !g_stopEvent) {
        return;
    }
    auto config = GetConfig();
    if (!config->settings.hideTabs && !config->settings.hideCommandBar) {
        return;
    }
    int expected = kTapIdle;
    if (!g_tapState.compare_exchange_strong(expected, kTapInjecting)) {
        return;
    }
    if (!StartWorker(InjectThreadProc, nullptr)) {
        g_tapState.store(kTapIdle);
    }
}

// Enjeksiyonu ve watcher'ı durdurur; bu DLL'in kodunu çalıştıran hiçbir
// yardımcı thread ya da XAML geri çağrısı kalmayana kadar bekler (Wh_ModUninit).
void StopXaml() {
    {
        // StartWorker/StartWatcher bu bayrağı aynı kilit altında okur: bundan
        // sonra yeni yardımcı thread ya da watcher kurulmaz.
        std::lock_guard<std::mutex> lock(g_watcherMutex);
        g_xamlStopping.store(true);
    }
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }

    // Yardımcı thread'ler (enjeksiyon, advise). Durdurmadan önce başlamış bir
    // enjeksiyon SetSite'ı tetikleyebilir; o artık yeni thread başlatmaz, ama
    // liste yine de boşalana kadar tekrarlanır.
    bool workerHung = false;
    for (;;) {
        std::vector<HANDLE> threads;
        {
            std::lock_guard<std::mutex> lock(g_watcherMutex);
            threads.swap(g_workerThreads);
        }
        if (threads.empty()) {
            break;
        }
        for (HANDLE thread : threads) {
            if (WaitForSingleObject(thread, 10000) != WAIT_OBJECT_0) {
                Wh_Log(L"XAML: worker thread did not finish");
                workerHung = true;
            }
            CloseHandle(thread);
        }
    }
    if (workerHung) {
        PinModule(L"XAML: a worker thread is still running mod code");
    }

    winrt::com_ptr<VisualTreeWatcher> watcher;
    {
        std::lock_guard<std::mutex> lock(g_watcherMutex);
        watcher = std::move(g_watcher);
    }
    if (watcher) {
        HRESULT hr = watcher->Unadvise();
        Wh_Log(L"XAML: UnadviseVisualTreeChange: 0x%08X",
               static_cast<unsigned>(hr));
    }
    // Unadvise öncesinde başlamış geri çağrılar (OnVisualTreeChange ve boşaltma
    // zamanlayıcıları). Bundan sonra gelen Tick'ler g_xamlStopping yüzünden
    // hiçbir şey yapmaz; zamanlayıcılar RestoreXaml'de kendi thread'lerinde
    // durdurulur.
    for (int i = 0; i < 5000 && g_xamlCallbacks.load() > 0; i++) {
        Sleep(1);
    }
    if (g_xamlCallbacks.load() > 0) {
        Wh_Log(L"XAML: %d visual tree callback(s) still running",
               g_xamlCallbacks.load());
        PinModule(L"XAML: visual tree callbacks are still in flight");
    }
    // Son referans: XAML Diagnostics kendi referansını Unadvise'da bıraktı.
    watcher = nullptr;
}

// Island yüksekliği değiştiğinde Explorer'ın yeniden ölçmesi için açık
// pencerelere (aynı boyutla) WM_SIZE bırakır. Mod kodu çalıştırmaz.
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

constexpr int kGlassRefreshPasses = 20;
constexpr DWORD kGlassRefreshMs = 50;

// WM_SIZE eşzamansız işlenir; yeni düzen oturana kadar kısa aralıklarla bakılır.
DWORD WINAPI RefreshGlassThreadProc(LPVOID) {
    GlassMap applied;
    for (int i = 0; i < kGlassRefreshPasses; i++) {
        if (WaitForSingleObject(g_stopEvent, kGlassRefreshMs) != WAIT_TIMEOUT) {
            break;
        }
        EnumWindows(RefreshGlassProc, reinterpret_cast<LPARAM>(&applied));
    }
    return 0;
}

void NudgeExplorerLayouts() {
    EnumWindows(NudgeExplorerProc, 0);
    // Mod kaldırılırken yardımcı thread başlatılmaz; Wh_ModUninit kendisi yapar.
    StartWorker(RefreshGlassThreadProc, nullptr);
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
    // Explorer penceresi ya da onun XAML island'ı oluştu: TAP henüz
    // enjekte edilmediyse enjeksiyon thread'i XAML hazır olunca enjekte eder.
    if (g_tapState.load() == kTapIdle &&
        (HasClassName(hwnd, L"CabinetWClass") ||
         (hWndParent &&
          HasClassName(hwnd, L"Microsoft.UI.Content.DesktopChildSiteBridge") &&
          HasClassName(GetAncestor(hwnd, GA_ROOT), L"CabinetWClass")))) {
        RequestTapInjection();
    }
    return hwnd;
}

// Pin ikonları için ExplorerFrame.dll'deki CNscTree::SetStateImageList sembol
// kancası kullanılmaz: kanca listeyi hiç kurdurmadığı için hidePins
// kapatılınca açık pencerelerde geri konacak bir liste kalmıyordu. Ağaç
// subclass'ı TVM_SETIMAGELIST(TVSIL_STATE)'i yakalar (bkz. Pin ikonları); her
// nav ağacı CreateWindowExW kancasında ya da Wh_ModAfterInit'te bağlandığı için
// aynı ağaçları kapsar ve sembol indirmesi gerektirmez.

// XamlIslandViewAdapter::get_DesiredSizeInPhysicalPixels
// (Windows.UI.FileExplorer.dll): Explorer XAML island'ının yüksekliğini buradan
// alır; island içeriğin boyuna göre küçülmez. Toolbar gizlendiyse ya da
// gizlenmesi bekleniyorsa (ShouldScaleIsland) yükseklik Styler'ın NoCommandBar
// değerine (136'da 87) ölçeklenir, böylece toolbar'ın yeri boş bir şerit olarak
// kalmaz. XAML enjeksiyonu başarısız olursa beklenti düşer ve yükseklik normale
// döner (DropCommandBarExpectation); toolbar kırpılmaz.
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
    if (SUCCEEDED(hr) && size && size->cy > 0 && !g_unloading.load() &&
        ShouldScaleIsland(GetConfig()->settings.hideCommandBar,
                          g_commandBarCollapsed.load(),
                          g_commandBarExpected.load())) {
        size->cy =
            MulDiv(size->cy, kFrameHeightNoCommandBar, kFrameHeightDefault);
    }
    return hr;
}

// Sembol bulunamazsa toolbar yine gizlenir ama yeri boş bir şerit kalır.
void HookIslandHeight() {
    HMODULE module = GetModuleHandleW(L"Windows.UI.FileExplorer.dll");
    if (!module) {
        module = LoadLibraryExW(L"Windows.UI.FileExplorer.dll", nullptr,
                                LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!module) {
        Wh_Log(L"island height hook unavailable (module not loaded)");
        return;
    }
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {L"public: virtual long __cdecl "
             L"XamlIslandViewAdapter::get_DesiredSizeInPhysicalPixels(struct "
             L"tagSIZE *)"},
            &XamlIslandViewAdapter_get_DesiredSizeInPhysicalPixels_Original,
            XamlIslandViewAdapter_get_DesiredSizeInPhysicalPixels_Hook,
            false,
        },
    };
    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks))) {
        Wh_Log(L"island height hook unavailable");
    }
}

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
    // En üstteki öğenin ayracı çizilmez (bkz. UpdateFirstDivider).
    if (t_paintingTree && item && !g_unloading.load()) {
        TreeState* state = GetTreeState(t_paintingTree);
        HTREEITEM root = GetRootItem(t_paintingTree);
        if (state && root &&
            TreeView_GetChild(t_paintingTree, root) == item) {
            return;
        }
    }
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

using DrawThemeBackground_t = decltype(&DrawThemeBackground);DrawThemeBackground_t DrawThemeBackground_Original;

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

BOOL Wh_ModInit() {
    // Önceki bir kapatmada DLL sabitlendiyse (PinModule) bu aynı görüntüdür ve
    // globaller önceki oturumun son değerlerini taşır; süreç başına bir kez
    // kurulan durum sıfırlanır.
    g_unloading.store(false);
    g_xamlStopping.store(false);
    g_xamlGeneration.fetch_add(1);
    g_tapState.store(kTapIdle);
    g_commandBarCollapsed.store(false);
    g_hiddenUnresolved.store(false);
    g_lastResolveAttempt.store(0);
    g_lightThemeCheckedAt.store(0);

    g_runMsg = RegisterWindowMessageW(L"ExplorerTweaks_Run");
    g_reapplyMsg = RegisterWindowMessageW(L"ExplorerTweaks_Reapply");
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_hiddenMutex = CreateMutexW(nullptr, FALSE, kHiddenMutexName);
    if (!g_hiddenMutex) {
        Wh_Log(L"CreateMutexW(%s) failed (%u); hiding is not synchronized "
               L"with other Explorer processes",
               kHiddenMutexName, GetLastError());
    }
    ReloadConfig();
    // Kancalardan önce: ilk pencere de baştan doğru yükseklikle kurulur.
    g_commandBarExpected.store(GetConfig()->settings.hideCommandBar);
    g_islandLayoutStale.store(false);
    ApplyHidden();
    if (!WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                        &CreateWindowExW_Original)) {
        Wh_Log(L"CreateWindowExW hook failed; only existing windows sorted");
    }
    HookIslandHeight();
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
            ReapplyNames(tree);
            ResortTree(tree);
        });
    });
    // Dosya listesi ve status bar çizgileri: mevcut DirectUI pencereleri
    // yeniden boyanır; çizgiler EndPaint kancasında çizilir.
    if (GetConfig()->settings.contentBox) {
        InvalidateFileLists();
    }
    // Açık Explorer penceresi varsa TAP hemen (XAML hazırsa) enjekte edilir;
    // yoksa ilk pencere oluşunca CreateWindowExW kancası tetikler. Bu pencereler
    // toolbar'lı yükseklikle kurulmuştu; toolbar gizlenince
    // (SetCommandBarCollapsed) yeniden ölçülürler.
    if (ScanExplorerWindows() & 1) {
        g_islandLayoutStale.store(true);
        RequestTapInjection();
    }
}

// Kancalar bundan sonra kaldırılır; o ana kadar hiçbir şey eklemezler ve
// davranışı değiştirmezler.
void Wh_ModBeforeUninit() {
    g_unloading.store(true);
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
}

// Kancalar kaldırıldıktan sonra, DLL boşaltılmadan önce çağrılır. Sıra:
// XAML watcher'ı durdur → XAML'i geri al → registry'yi geri yükle → ağaçları
// ayır → DirectUI pencerelerini çizgisiz yeniden boya. Sonunda mod koduna işaret eden hiçbir subclass, kanca, geri çağrılı
// zamanlayıcı, XAML geri çağrısı ya da yardımcı thread kalmamalıdır.
void Wh_ModUninit() {
    g_unloading.store(true);
    bool hadCommandBarHidden = g_commandBarCollapsed.load() ||
                               GetConfig()->settings.hideCommandBar;

    // 0. Kuralsız, her şeyi kapalı bir Config yayınlanır. Bundan sonra hiçbir
    // yol (ayar değişikliği, CLSID yeniden denemesi, XAML) gizleme ya da
    // yeniden adlandırma uygulamaz; ağaçlar adlarını bununla geri alır.
    {
        auto empty = std::make_shared<Config>();
        empty->settings.hideTabs = false;
        empty->settings.hideCommandBar = false;
        empty->settings.hidePins = false;
        empty->settings.subtleDividers = false;
        empty->settings.softSelection = false;
        empty->settings.headerUnderline = false;
        empty->settings.contentBox = false;
        empty->settings.pinnedPosition = PinnedPosition::Default;
        std::shared_ptr<const Config> old;
        std::lock_guard<std::mutex> lock(g_configMutex);
        old = std::exchange(g_config, std::move(empty));
    }
    // Kancalar kalktı; ağaçlar Windows'un ayraç rengi ve vurgusuyla yeniden
    // boyanır.
    InvalidateNavTrees();
    InvalidateFileLists();

    // 1. TAP/watcher: enjeksiyon ve advise thread'lerini bekle, Unadvise.
    StopXaml();
    // 2. XAML değişikliklerini sahibi olan UI thread'lerinde geri al.
    RestoreXaml();
    if (hadCommandBarHidden) {
        // Island yükseklik kancası kalktı; Explorer yeniden ölçsün. Cam bölgesi
        // de normal yüksekliğe döner (yardımcı thread'ler artık başlatılmaz).
        NudgeExplorerLayouts();
        GlassMap applied;
        for (int i = 0; i < 6; i++) {
            Sleep(kGlassRefreshMs);
            EnumWindows(RefreshGlassProc, reinterpret_cast<LPARAM>(&applied));
        }
    }
    // 3. Registry ile gizleme (ApplyHidden artık g_unloading yüzünden
    // yeniden gizlemez).
    RestoreAllHidden();

    // 4. Ağaçlar: adlar boş Config ile orijinallerine döner, sonra
    // subclass'lar kaldırılır, zamanlayıcılar öldürülür ve state image list
    // geri konur. Her ağacın kendi thread'inde.
    std::vector<HWND> trees;
    {
        std::lock_guard<std::mutex> lock(g_treesMutex);
        trees.assign(g_trees.begin(), g_trees.end());
    }
    for (HWND tree : trees) {
        RunOnWindowThread(tree, [tree] {
            if (!GetTreeState(tree)) {
                return;  // yok edildi (WM_NCDESTROY zaten ayırdı)
            }
            ReapplyNames(tree);
            DetachTree(tree);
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

    // 5. Dosya listesi ve status bar çizgileri: BeginPaint/EndPaint kancaları
    // kalktı (subclass yok); çizgi çizilmiş pencereler çizgisiz yeniden
    // boyanır (Explorer pencerelerindekiler InvalidateFileLists ile zaten).
    InvalidateContentBoxes();
    {
        std::lock_guard<std::mutex> lock(g_contentBoxMutex);
        g_contentBoxes.clear();
    }

    // Sabitlendiyse geride kalan kod bu tutamaçları hâlâ kullanabilir;
    // kapatılmaz (süreç ömrü boyunca küçük bir sızıntı).
    if (!g_modulePinned.load()) {
        if (g_stopEvent) {
            CloseHandle(g_stopEvent);
            g_stopEvent = nullptr;
        }
        if (g_hiddenMutex) {
            CloseHandle(g_hiddenMutex);
            g_hiddenMutex = nullptr;
        }
    }
}

void Wh_ModSettingsChanged() {
    bool oldHideCommandBar = GetConfig()->settings.hideCommandBar;
    ReloadConfig();
    if (GetConfig()->settings.hideCommandBar != oldHideCommandBar) {
        // TAP zaten kuruluysa toolbar aşağıda hemen gizlenir; beklenti yalnızca
        // enjeksiyon daha yapılmadıysa gerekir.
        g_commandBarExpected.store(!oldHideCommandBar &&
                                   g_tapState.load() != kTapInjected);
    }
    ApplyHidden();

    // XAML: izlenen elemanlar yeni ayarlara getirilir; gizleme yeni açıldıysa
    // ve TAP yoksa enjeksiyon başlar (mevcut pencereler Advise'da yeniden
    // bildirilir).
    ReapplyXaml();
    RequestTapInjection();
    if (GetConfig()->settings.hideCommandBar != oldHideCommandBar) {
        NudgeExplorerLayouts();
    }

    // Bağlı tüm ağaçlar (Explorer pencereleri ve Explorer'ın barındırdığı
    // dosya diyalogları). Kopya kilit altında alınır, kilit RunOnWindowThread
    // öncesinde bırakılır.
    std::vector<HWND> trees;
    {
        std::lock_guard<std::mutex> lock(g_treesMutex);
        trees.assign(g_trees.begin(), g_trees.end());
    }
    for (HWND tree : trees) {
        RunOnWindowThread(tree, [tree] {
            // Ağaç bu arada yok edilmiş ve tutamaç yeniden kullanılmış olabilir.
            if (!GetTreeState(tree)) {
                return;
            }
            ApplyPinIcons(tree);
            ReapplyNames(tree);
            ResortTree(tree);
        });
    }

    // Ayraç rengi ve seçim vurgusu: tema bilgisi yeniden okunur ve ağaçlar
    // yeniden boyanır.
    g_lightThemeCheckedAt.store(0);
    InvalidateNavTrees();
    InvalidateFileLists();
    InvalidateContentBoxes();
}

#endif  // ET_LOGIC_ONLY
