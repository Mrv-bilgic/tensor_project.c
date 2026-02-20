# tensor_project.c
# Gömülü Sistemler İçin Dinamik Tensor Tasarımı

Bu proje, RAM kısıtlı mikrodenetleyiciler (Arduino, ESP32 vb.) üzerinde yapay zeka modelleri (TinyML) çalıştırırken bellek kullanımını optimize etmek amacıyla geliştirilmiş ilkel bir **C Tensor** yapısıdır.

## 🛠 Teknik Detaylar
- **Veri Yapısı:** `union` ve `struct` kullanılarak hibrit bir bellek yönetimi sağlandı.
- **Desteklenen Tipler:** 32-bit Float ve 8-bit Integer (Quantized).
- **Senaryo:** Ses sinyali analizi (Audio Amplitude Analysis).

## 🤖 Agentic Kodlama Süreci
Bu proje Gemini AI ile iş birliği içerisinde geliştirilmiştir:
1. Bellek mimarisi için `union` yapısı üzerine karar verildi.
2. `Float32` verilerin `Int8` formatına dönüştürülmesi için ölçekleme algoritması eklendi.
3. Bellek analizi raporlama modülü entegre edildi.

## 🚀 Çalıştırma
`gcc main.c -o tensor_project`
`./tensor_project`
