// Saf mantık testleri. Windhawk başlıkları olmadan derlenir.
#define ET_LOGIC_ONLY
#include "../explorer-tweaks.wh.cpp"

#include <cstdio>
#include <vector>

static int g_failures = 0;

#define CHECK(cond)                                                      \
    do {                                                                 \
        if (!(cond)) {                                                   \
            std::printf("%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, \
                        #cond);                                          \
            g_failures++;                                                \
        }                                                                \
    } while (0)

static void test_retry_delay() {
    CHECK(RetryDelay(10000, 4000, 5000) == 0);  // süre doldu
    CHECK(RetryDelay(9000, 4000, 5000) == 0);   // tam sınırda
    CHECK(RetryDelay(6000, 4000, 5000) == 3000);
    CHECK(RetryDelay(4000, 4000, 5000) == 5000);
    CHECK(RetryDelay(3000, 4000, 5000) == 5000);  // saat geride: bekle
}

static void test_glass_top() {
    CHECK(GlassTop(RECT{13, 4, 2386, 174}, 1546) == 174);
    CHECK(GlassTop(RECT{13, 4, 2386, 272}, 1546) == 272);
    // Ön yüklenmiş gizli pencere: island bütün pencereyi kaplar, dokunulmaz.
    CHECK(!GlassTop(RECT{13, 0, 2386, 1546}, 1546));
    CHECK(!GlassTop(RECT{0, 0, 0, 0}, 1546));       // island henüz boş
    CHECK(!GlassTop(RECT{13, -200, 2386, -30}, 1546));
    CHECK(!GlassTop(RECT{13, 4, 2386, 174}, 0));
}

static void test_divider_color_override() {
    auto on = DividerColorOverride(true, true);
    CHECK(on.has_value());
    CHECK(on.value_or(0) == RGB(0xF7, 0xF7, 0xF7));
    CHECK(!DividerColorOverride(true, false).has_value());
    CHECK(!DividerColorOverride(false, true).has_value());
    CHECK(!DividerColorOverride(false, false).has_value());
}

static void test_soft_selection_color() {
    // TVP_TREEITEM = 1; TREIS_HOT = 2, SELECTED = 3, SELECTEDNOTFOCUS = 5,
    // HOTSELECTED = 6.
    CHECK(SoftSelectionColor(true, true, 1, 2).value_or(0) ==
          RGB(0xEE, 0xF5, 0xFC));
    CHECK(SoftSelectionColor(true, true, 1, 3).value_or(0) ==
          RGB(0xE1, 0xEE, 0xFB));
    CHECK(SoftSelectionColor(true, true, 1, 5).value_or(0) ==
          RGB(0xED, 0xED, 0xED));
    CHECK(SoftSelectionColor(true, true, 1, 6).value_or(0) ==
          RGB(0xD9, 0xE8, 0xF8));
    // Diğer durumlar (NORMAL=1, DISABLED=4, 7) ve diğer parçalar dokunulmaz.
    CHECK(!SoftSelectionColor(true, true, 1, 1).has_value());
    CHECK(!SoftSelectionColor(true, true, 1, 4).has_value());
    CHECK(!SoftSelectionColor(true, true, 1, 7).has_value());
    CHECK(!SoftSelectionColor(true, true, 2, 2).has_value());
    CHECK(!SoftSelectionColor(true, true, 0, 0).has_value());
    // Ayar kapalı ya da koyu tema.
    CHECK(!SoftSelectionColor(false, true, 1, 2).has_value());
    CHECK(!SoftSelectionColor(true, false, 1, 2).has_value());
    CHECK(!SoftSelectionColor(false, false, 1, 6).has_value());
}

static void test_soft_selection_metrics() {
    CHECK(SoftSelectionInset(96) == 6);
    CHECK(SoftSelectionInset(144) == 9);
    CHECK(SoftSelectionInset(192) == 12);
    CHECK(SoftSelectionRadius(96) == 4);
    CHECK(SoftSelectionRadius(144) == 6);
    CHECK(SoftSelectionRadius(192) == 8);
}

static void test_soft_selection_rect() {
    RECT r = SoftSelectionRect({10, 20, 210, 44}, 96);
    CHECK(r.left == 16 && r.right == 204 && r.top == 20 && r.bottom == 44);
    // Çok dar dikdörtgen ters dönmez.
    RECT narrow = SoftSelectionRect({0, 0, 8, 10}, 96);
    CHECK(narrow.left <= narrow.right);
    CHECK(narrow.top == 0 && narrow.bottom == 10);
}

static void test_header_theme_class() {
    CHECK(IsHeaderThemeClass(L"Header"));
    CHECK(IsHeaderThemeClass(L"header"));
    CHECK(IsHeaderThemeClass(L"HEADER"));
    CHECK(IsHeaderThemeClass(L"ItemsView::Header"));
    CHECK(IsHeaderThemeClass(L"itemsview::header"));
    CHECK(IsHeaderThemeClass(L"Foo;Header"));
    CHECK(IsHeaderThemeClass(L"Header;Foo"));
    CHECK(IsHeaderThemeClass(L"Foo;ItemsView::Header;Bar"));
    CHECK(!IsHeaderThemeClass(L"HeaderX"));
    CHECK(!IsHeaderThemeClass(L"XHeader"));
    CHECK(!IsHeaderThemeClass(L"ItemsView::HeaderX"));
    CHECK(!IsHeaderThemeClass(L"ListView"));
    CHECK(!IsHeaderThemeClass(L"ItemsView"));
    CHECK(!IsHeaderThemeClass(L""));
    CHECK(!IsHeaderThemeClass(L";"));
}

static void test_header_underline_rect() {
    RECT r = HeaderUnderlineRect({10, 20, 210, 72});
    CHECK(r.left == 10 && r.right == 210 && r.top == 71 && r.bottom == 72);
}

static bool RectIs(const RECT& r, int l, int t, int rt, int b) {
    return r.left == l && r.top == t && r.right == rt && r.bottom == b;
}

static void test_status_top_y() {
    // Nav pane ve DefView aynı y'de biter; altında status bar şeridi kalır.
    CHECK(StatusTopY({{0, 0, 600, 1064}, {600, 0, 2252, 1064}}, 1114) ==
          std::optional<int>(1064));
    // Farklı yükseklikler: en alttaki kenar.
    CHECK(StatusTopY({{0, 0, 600, 1000}, {600, 0, 2252, 1064}}, 1114) ==
          std::optional<int>(1064));
    // Status bar kapalı: çocuklar alt kenara kadar iner.
    CHECK(!StatusTopY({{0, 0, 600, 1114}, {600, 0, 2252, 1114}}, 1114));
    CHECK(!StatusTopY({{0, 0, 600, 1200}}, 1114));
    // Çocuk yok ya da hepsi boş.
    CHECK(!StatusTopY({}, 1114));
    CHECK(!StatusTopY({{10, 10, 10, 500}, {0, 20, 300, 20}}, 1114));
    // Boş dikdörtgenler sayılmaz.
    CHECK(StatusTopY({{0, 0, 600, 1064}, {5, 1100, 5, 1110}}, 1114) ==
          std::optional<int>(1064));
    // Alt kenarı 0 ya da üstünde olan çocuk çizgi vermez.
    CHECK(!StatusTopY({{0, -50, 600, 0}}, 1114));
}

static void test_status_border_rect() {
    auto r = StatusBorderRect({{0, 0, 600, 1064}, {600, 0, 2252, 1064}}, 2252,
                              1114);
    CHECK(r && RectIs(*r, 0, 1064, 2252, 1065));
    CHECK(!StatusBorderRect({{0, 0, 600, 1114}}, 2252, 1114));
    CHECK(!StatusBorderRect({{0, 0, 600, 1064}}, 0, 1114));
}

static void test_right_border_rect() {
    auto r = RightBorderRect(1200, 64, 1650, 1064);
    CHECK(r && RectIs(*r, 1199, 64, 1200, 1064));
    // Son sütun pencerenin sağ kenarına kadar: son piksel hâlâ içeride.
    r = RightBorderRect(1650, 64, 1650, 1064);
    CHECK(r && RectIs(*r, 1649, 64, 1650, 1064));
    // Pencerenin dışında (yatay kaydırılmış ya da geniş sütunlar).
    CHECK(!RightBorderRect(1651, 64, 1650, 1064));
    CHECK(!RightBorderRect(0, 64, 1650, 1064));
    CHECK(!RightBorderRect(-20, 64, 1650, 1064));
    // Başlık alt kenarı pencerenin altında ya da üstünde.
    CHECK(!RightBorderRect(1200, 1064, 1650, 1064));
    r = RightBorderRect(1200, -5, 1650, 1064);
    CHECK(r && RectIs(*r, 1199, 0, 1200, 1064));
}

static void test_header_gap_rect() {
    // 200%: nav pane 0..592, dosya listesi 600..2252, başlık alt kenarı 52.
    auto r = HeaderGapRect(592, {600, 0, 2252, 1064}, 52);
    CHECK(r && r->left == 592 && r->right == 600 && r->top == 51 &&
          r->bottom == 52);
    // Dosya listesi aşağıda başlıyor.
    r = HeaderGapRect(592, {600, 10, 2252, 1064}, 52);
    CHECK(r && r->top == 61 && r->bottom == 62);
    // Boşluk yok / çakışma.
    CHECK(!HeaderGapRect(600, {600, 0, 2252, 1064}, 52));
    CHECK(!HeaderGapRect(610, {600, 0, 2252, 1064}, 52));
    // Başlık yok ya da pencerenin dışında.
    CHECK(!HeaderGapRect(592, {600, 0, 2252, 1064}, 0));
    CHECK(!HeaderGapRect(592, {600, 0, 2252, 40}, 52));
    CHECK(!HeaderGapRect(592, {600, 0, 600, 1064}, 52));
}

static void test_status_button_rect() {
    // 200%: status bar 1064'te başlıyor; 40x50 kutu, DC = istemci.
    RECT box{2100, 1064, 2150, 1114};
    auto r = StatusButtonRect(box, box, 1064, 192);
    CHECK(r && r->left == 2104 && r->top == 1068 && r->right == 2146 &&
          r->bottom == 1110);
    // Bellek DC'si: DC koordinatları küçültülür, istemci dikdörtgeni karar
    // için kullanılır.
    RECT dc{20, 0, 70, 50};
    r = StatusButtonRect(dc, box, 1064, 192);
    CHECK(r && r->left == 24 && r->top == 4 && r->right == 66 &&
          r->bottom == 46);
    // Şeridin 1 piksel üstü kabul, daha yukarısı değil.
    RECT up1{2100, 1063, 2150, 1113};
    CHECK(StatusButtonRect(up1, up1, 1064, 192));
    RECT up2{2100, 1062, 2150, 1112};
    CHECK(!StatusButtonRect(up2, up2, 1064, 192));
    // Büyük: 80 sınırı (40 DIP @200%) aşılıyor.
    RECT wide{1000, 1064, 1081, 1114};
    CHECK(!StatusButtonRect(wide, wide, 1064, 192));
    RECT tall{2100, 1064, 2150, 1145};
    CHECK(!StatusButtonRect(tall, tall, 1064, 192));
    RECT edge{1000, 1064, 1080, 1144};
    CHECK(StatusButtonRect(edge, edge, 1064, 192));
    // 100%: sınır 40, girinti 2.
    RECT small{500, 300, 524, 324};
    r = StatusButtonRect(small, small, 300, 96);
    CHECK(r && r->left == 502 && r->top == 302 && r->right == 522 &&
          r->bottom == 322);
    // Boş ya da küçültülünce boşalan.
    RECT empty{10, 1064, 10, 1080};
    CHECK(!StatusButtonRect(empty, empty, 1064, 192));
    RECT tiny{10, 1064, 18, 1072};
    CHECK(!StatusButtonRect(tiny, tiny, 1064, 192));
}

static void test_header_geometry_accumulate() {
    HeaderGeometry g;
    CHECK(!g.valid);
    AccumulateHeaderItem(g, {0, 0, 400, 64});
    CHECK(g.valid && g.top == 0 && g.bottom == 64 && g.right == 400);
    AccumulateHeaderItem(g, {400, 0, 900, 64});
    AccumulateHeaderItem(g, {900, 2, 1200, 66});
    CHECK(g.valid && g.top == 0 && g.bottom == 66 && g.right == 1200);
    // Boş dikdörtgen sayılmaz.
    HeaderGeometry e;
    AccumulateHeaderItem(e, {10, 10, 10, 64});
    CHECK(!e.valid);
}

static void test_next_header_geometry() {
    HeaderGeometry stored{true, 0, 64, 1200};
    HeaderGeometry none;
    HeaderGeometry wider{true, 0, 64, 1300};
    HeaderGeometry partial{true, 0, 64, 400};  // yalnızca ilk sütun boyandı

    // İlk ölçüm.
    HeaderGeometry g = NextHeaderGeometry(none, wider, {0, 0, 1650, 1064});
    CHECK(g.valid && g.right == 1300);
    // Daha geniş: her zaman alınır.
    g = NextHeaderGeometry(stored, wider, {0, 0, 1650, 64});
    CHECK(g.valid && g.right == 1300);
    // Kısmi boyama (hover): son sütun boyanmadı, eski değer kalır.
    g = NextHeaderGeometry(stored, partial, {0, 0, 400, 64});
    CHECK(g.valid && g.right == 1200);
    // Güncelleme eski son kenarı kapsıyor ama daha dar çizildi: sütun daraldı.
    g = NextHeaderGeometry(stored, partial, {0, 0, 1650, 1064});
    CHECK(g.valid && g.right == 400);
    // Başlık şeridini kapsayan boyamada hiç başlık öğesi yok: başlık gitti
    // (ör. Simgeler görünümüne geçildi).
    g = NextHeaderGeometry(stored, none, {0, 0, 1650, 1064});
    CHECK(!g.valid);
    g = NextHeaderGeometry(stored, none, {500, 10, 600, 20});
    CHECK(!g.valid);
    // Başlık şeridine değmeyen boyama (dosya öğesi hover'ı, eski çizgi
    // şeridi): korunur.
    g = NextHeaderGeometry(stored, none, {0, 64, 1650, 1064});
    CHECK(g.valid && g.right == 1200);
    g = NextHeaderGeometry(stored, none, {1199, 64, 1200, 1064});
    CHECK(g.valid && g.right == 1200);
    // Son sütunun sağında kalan başlık şeridi: öğe çizilmez, korunur.
    g = NextHeaderGeometry(stored, none, {1200, 0, 1650, 64});
    CHECK(g.valid && g.right == 1200);
    // Boş güncelleme: değişmez.
    g = NextHeaderGeometry(stored, none, {0, 0, 0, 0});
    CHECK(g.valid && g.right == 1200);
}

int main() {
    test_status_top_y();
    test_glass_top();
    test_status_border_rect();
    test_right_border_rect();
    test_header_gap_rect();
    test_status_button_rect();
    test_header_geometry_accumulate();
    test_next_header_geometry();
    test_divider_color_override();
    test_soft_selection_color();
    test_soft_selection_metrics();
    test_soft_selection_rect();
    test_header_theme_class();
    test_header_underline_rect();
    test_retry_delay();
    if (g_failures != 0) {
        std::printf("%d check(s) failed\n", g_failures);
        return 1;
    }
    std::printf("all checks passed\n");
    return 0;
}
