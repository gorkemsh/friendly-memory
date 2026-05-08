# Agent 4: UI/UX & Engineering Visualization (v4.0)

## Hedef
Frontend'i gerçek zamanlı bir "Mühendislik Dashboard"una dönüştürmek ve veri derinliğini kullanıcıya hissettirmek.

## Görevler

### 1. Extensive Technical Specs View
- **Detay Paneli**: Arama sonuçlarında bir parçaya tıklandığında açılan modalı güncelle.
- **Dynamic Content**: `raw_json_string` içindeki tüm teknik özellikleri (Specifications, Materials, etc.) şık bir tablo veya grid yapısında sergile. Sadece temel alanlarla sınırlı kalma.

### 2. Multi-Hash Analytics Dashboard
- **Collision Chart**: `/api/analytics/hashes` endpoint'inden gelen gerçek verilerle DJB2, Jenkins ve MurmurHash3'ün çarpışma oranlarını yan yana gösteren bir Chart.js Bar Chart ekle.
- **Speed Chart**: Aynı algoritmaların işlem sürelerini (mikrosaniye/milisaniye) kıyaslayan bir grafik ekle.

### 3. Search UI Update
- **Global Search**: Aramanın artık sadece parça numarası değil, kategori ("Spacers" gibi) ve açıklama bazlı da sonuç getirdiğini kullanıcıya hissettir (Arama ipuçları ekle).

### 4. Graph & Tree Deep Dive
- AVL Tree path bilgisini (kategori yolu) görselleştir.
- Graph alternatiflerini "Compatible Parts" başlığı altında bir carousel veya grid olarak sun.

## Teknik Standartlar
- **Data-Driven**: Statik hiçbir veri kalmamalı. Her metrik API'den gelen gerçek zamanlı hesaplamaya dayanmalı.
- **UX**: 1.6M kayıt taranırken arayüzün "donmaması" için loading state'leri ekle.
