# Agentic Coding Süreci Notları

Bu proje geliştirilirken Gemini AI bir "Yazılım Ortağı" olarak kullanılmıştır. İzlenen adımlar:

1. **İhtiyaç Analizi:** Gömülü sistemlerdeki RAM kısıtları tartışıldı.
2. **Mimari Karar:** `void*` yerine daha ilkel ve güvenli olan `union` yapısı ile bellek yönetimi yapılmasına karar verildi.
3. **Fonksiyonel Geliştirme:** Önce temel yapı, ardından float-to-int8 dönüşüm (quantization) algoritması AI rehberliğinde yazdırıldı.
4. **Senaryo Testi:** Yazılan yapının test edilmesi için "Ses Analizi" örneği kurgulandı.
