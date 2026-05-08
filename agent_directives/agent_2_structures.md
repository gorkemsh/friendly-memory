# Agent 2: Advanced Structures Directive (v2.0)

## Hedef
Yönergedeki eksik veri yapılarını (Tree, Graph, Heap) projeye entegre ederek "mühendislik derinliği" puanını artırmak.

## Görevler
1. **AVL Tree (Kategori Hiyerarşisi)**:
   - Parçaları kategorilerine göre hiyerarşik bir ağaç yapısında sakla.
   - Kategori bazlı sorgulamaları O(log N) seviyesine çek.
2. **Max-Heap (Priority Queue)**:
   - AOG (Aircraft On Ground) aciliyet durumunu modelle.
   - En kritik parçaları (fiyat, stok azlığı veya aciliyet kodu bazlı) her zaman en tepede tut.
3. **Graph (Uyumluluk Analizi)**:
   - Parçalar arasındaki "alternatif parça" veya "birlikte kullanılır" ilişkisini bir Graf yapısı ile modelle.
   - Bir parça arandığında, Graf üzerinden uyumlu diğer parçaları da getir.
4. **Multi-Hash Analizi**:
   - Mevcut Hash Table'ı geliştir. DJB2, MurmurHash ve Jenkins algoritmalarını implement et.
   - Karşılaştırmalı analiz için altyapı hazırla.

## Kritik Kural
Tüm yapılar Agent 1'in hazırladığı Memory Pool üzerinden çalışmalıdır.
