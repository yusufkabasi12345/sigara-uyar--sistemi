# OpenCV Yüz ve Ağız Bölgesi Takip Prototipi

C++ ve OpenCV kullanılarak geliştirilmiş temel bir gerçek zamanlı kamera prototipidir.

## Ne Yapar?
- Kameradan canlı görüntü alır ve `haarcascade_frontalface_default.xml` kullanarak yüz tespiti yapar.
- Algılanan yüzün alt bölgesini (`ROI`) seçip kontrast/kontur tabanlı basit bir filtreyle ince/açık tonlu aday bölgeleri kontrol eder.
- `ESC` tuşuna basıldığında pencereyi kapatır.

## Notlar
- Bu çalışma bir öğrenme/prototip uygulamasıdır; ışık koşulları ve arka plan nesneleri yanlış pozitif veya negatif üretebilir.
- Çalıştırırken `haarcascade_frontalface_default.xml` dosyasının çalışma dizininde bulunması gerekir.
