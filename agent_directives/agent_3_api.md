# Agent 3: API & Advanced Analytical Logic (v4.0)

## Hedef
Arama kapasitesini genişletmek, gerçek hash analizlerini sunmak ve veri detaylarını maksimize etmek.

## Görevler
1. **Search Logic Fix (`/api/search/filter`)**:
   - **Sorun**: "Spacers" araması sonuç dönmüyor çünkü sadece `part_number` kontrol ediliyor.
   - **Çözüm**: Arama mantığını `part_number`, `category` ve `short_description` alanlarını kapsayacak şekilde (`strstr` ile) genişlet. Case-insensitive arama desteği ekle.
2. **Real Hash Analytics (`/api/analytics/hashes`)**:
   - **Görev**: Sadece demo verisi değil, gerçek bir analiz yap.
   - **Yöntem**: Tüm envanteri sırasıyla `hash_djb2`, `hash_jenkins` ve `hash_murmur3` fonksiyonlarından geçirerek her biri için gerçek **collision (çarpışma)** sayılarını hesapla ve milisaniye cinsinden hızlarını ölçüp döndür.
3. **Extensive Data Injection**:
   - `/api/search/exact` yanıtına `raw_json_string` alanını ekle. Bu sayede frontend, parçanın orijinal JSON'undaki tüm teknik detayları (specifications) ayrıştırıp gösterebilecek.

## Kritik Mühendislik Kuralları
- **Performans**: Hash analizi 1.6M kayıt için ağır olabilir; sonucu cache'le veya optimize et.
- **Güvenlik**: `raw_json_string` dönerken belleği `pool_alloc` üzerinden güvenli yönet.
