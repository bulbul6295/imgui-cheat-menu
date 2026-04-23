# BulbulMenu

DirectX 9 tabanlı ImGui menü sistemi ve loader uygulaması.

## Özellikler

- DirectX 9 ile render edilen modern UI
- ImGui tabanlı kullanıcı arayüzü
- Loader sistemi
- Özelleştirilebilir tema ve renkler
- Font desteği (Inter, Font Awesome)

## Gereksinimler

- Visual Studio 2022 (v144 platform toolset)
- Windows SDK 10.0
- DirectX 9 SDK
- C++17 desteği

## Kurulum

1. Projeyi klonlayın:
```bash
git clone https://github.com/kullaniciadi/bulbulMenu.git
cd bulbulMenu
```

2. Visual Studio ile `bulbulMenu.sln` dosyasını açın

3. Solution'ı derleyin (Build > Build Solution veya Ctrl+Shift+B)

## Projeler

### BulbulMenu
Ana menü uygulaması. DirectX 9 ile render edilen ImGui arayüzü içerir.

### BulbulLoader
Loader uygulaması. Oyun seçimi ve oturum yönetimi için kullanılır.

## Derleme

### Visual Studio ile:
- Solution'ı açın ve F5 ile çalıştırın
- Release build için Configuration Manager'dan Release seçin

### Komut satırı ile:
```bash
build.bat
```

## Klasör Yapısı

```
bulbulMenu/
├── imgui/              # ImGui kütüphanesi
├── fonts/              # Font dosyaları
├── loader/             # Loader projesi
├── gui.cpp/h           # Ana GUI implementasyonu
├── main.cpp            # Ana giriş noktası
└── stb_image.h         # Görsel yükleme kütüphanesi
```

## Lisans

Bu proje eğitim amaçlıdır.

## Katkıda Bulunma

Pull request'ler kabul edilir. Büyük değişiklikler için lütfen önce bir issue açın.
