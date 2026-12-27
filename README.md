# Explorer Tweaks

Windows 11 File Explorer'a küçük görsel düzeltmeler yapan, tek başına çalışan bir [Windhawk](https://windhawk.net) modu. Başka modlara bağlı değildir. Tüm kod tek dosyadadır: `explorer-tweaks.wh.cpp`.

## Özellikler

- **Toolbar'ı (command bar) gizler.** Yeri boş kalmaz, dosya listesi yukarı kayar.
- **Pin ikonlarını kaldırır.** Quick Access'teki pinli öğelerin yanındaki pin simgesi görünmez. Ayar kapatılınca ikonlar açık pencerelerde de hemen geri gelir.
- **Sol menü ayraçlarını sadeleştirir.** Yatay ayraçlar, sağdaki dikey ayraçla aynı renkte (#F7F7F7) çizilir. Kalınlık ve kenar boşlukları değişmez.
- **Sol menü seçimini yumuşatır.** Seçili ya da üzerine gelinen öğenin arka planı daha soluk, kenarlıksız, yuvarlak köşeli ve kenarlardan içeride çizilir.
- **Sütun başlığının altına çizgi ekler.** Ayrıntılar görünümünde sütun başlıklarının altına, aralarındaki dikey çizgilerle aynı tipte (1 piksel, #E5E5E5) bir çizgi çizilir; çizgi son sütunun sağ kenarında biter.
- **Dosya listesi ve status bar çizgileri.** Status bar'ın üstüne pencerenin tam genişliğinde, dosya listesinin sağına da son sütun başlığının sağ kenarı hizasında aynı tipte çizgiler çizilir. Status bar kapalıysa üst çizgi çizilmez.

Toolbar ve pin ikonları dışındaki özellikler yalnızca açık temada etkilidir; koyu temada Windows'un kendi çizimi kalır.

## Kurulum

1. [Windhawk](https://windhawk.net)'ı kurun.
2. Windhawk'ta **Create a New Mod** düğmesine tıklayın.
3. Editördeki içeriği silip `explorer-tweaks.wh.cpp` dosyasının tamamını yapıştırın.
4. **Compile Mod** düğmesine tıklayın. Derleme bitince mod etkinleşir.
5. Ayarları modun **Settings** sekmesinden değiştirin.

Modu kaldırmak için Windhawk'ta kapatmanız ya da silmeniz yeterlidir.

## Ayarlar

| Ayar | Varsayılan | Açıklama |
|---|---|---|
| `hideCommandBar` | `true` | Toolbar'ı gizle |
| `hidePins` | `true` | Quick Access pin ikonlarını kaldır |
| `subtleDividers` | `true` | Sol menü ayraçlarını sadeleştir |
| `softSelection` | `true` | Sol menü seçimini yumuşat |
| `headerUnderline` | `true` | Sütun başlığının altına çizgi ekle |
| `contentBox` | `true` | Dosya listesi ve status bar çizgileri |

## 2.0'da kaldırılanlar

Tab gizleme ile sol menüyü sıralama, yeniden adlandırma ve öğe gizleme kaldırıldı. 1.0.0, tab ve toolbar'a XAML Diagnostics ile ulaşıyordu; bu yöntem kapanan her Explorer penceresinin arayüz nesnelerini Explorer kapanana kadar bellekte tutuyordu (ölçümde pencere başına yaklaşık 9 MB). Toolbar artık bu yöntem olmadan, Explorer onu oluştururken gizlenir. Kaldırılan özellikler gerekiyorsa 1.0.0 sürümü git geçmişindedir (`b18b55c`).

1.0.0'dan geçerken eski sürüm kapanırken kendi değişikliklerini geri alır; birikmiş belleği boşaltmak için Explorer'ı bir kez yeniden başlatın.

## Geliştirme

Gereksinimler: Windows 11 ve Windhawk (derleyicisi `C:\Program Files\Windhawk\Compiler` altında olmalı).

```powershell
# Modu Windhawk'ın derleyicisiyle derler (build\explorer-tweaks.dll)
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/build.ps1 -Mod

# Saf mantık birim testlerini derleyip çalıştırır (tests/logic_test.cpp)
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/build.ps1 -Test

# Mod yüklüyken açık Explorer pencerelerinde pin ikonlarının gizli olduğunu denetler (salt okunur)
powershell -NoProfile -ExecutionPolicy Bypass -File tests/verify-pins.ps1
```

`scripts/build.ps1 -Mod`, Windhawk'ın kendi derleme komutunu (mod kimliği ve sürümü, `windhawk.lib`, `@compilerOptions`) birebir kullanır.

## Bilinen kısıtlar

- Mod etkinleştirilmeden önce açılmış pencerelerde toolbar, pencere yeniden açılınca gizlenir. Explorer bir sonraki pencereyi önceden hazırladığı için bu, açılan ilk yeni pencere için de geçerli olabilir.
- Toolbar gizleme Windows'un dahili fonksiyon adlarına dayanır; bir Windows güncellemesi bunları değiştirirse toolbar yalnızca görünür kalır.
- Mod etkinleştirilmeden önce açılmış pencerelerde sütun başlığı ve dosya listesi çizgilerinin görünmesi için pencereyi yeniden açmak gerekebilir.
- **Kapsam dışı:** başka uygulamaların Aç/Kaydet pencereleri (`explorer.exe` dışında çalışırlar) ve Windows 10.

## Lisans

[GNU GPL v3.0](LICENSE)
