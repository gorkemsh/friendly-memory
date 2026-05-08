# Agent 1: Core & Memory Engine Directive (v2.0)

## Hedef
Hocanın "ilkel bellek yönetimi" eleştirisini gidermek ve sistemi profesyonel bir "Memory Pool" altyapısına taşımak.

## Görevler
1. **Pool Allocation (Arena Management)**: 
   - 1.6 milyon kayıt için her seferinde `malloc` çağırmak yerine, büyük bellek blokları tahsis eden ve `FastenerPart` nesnelerini bu bloklardan dağıtan bir yapı kur.
   - Fragmantasyonu sıfıra indir.
2. **Flexible Shell (Dinamik String)**:
   - `char part_number[64]` gibi sabit boyutlu alanları `char*` yapısına çevir.
   - Belleği sadece ihtiyaç duyulan karakter sayısı kadar tahsis et.
3. **Güvenli Tahsis**:
   - Tüm bellek işlemlerini (`malloc`, `calloc`, `realloc`) kontrol eden ve hata durumunda (NULL dönmesi) sistemi güvenli şekilde kapatan/raporlayan bir wrapper yaz.
4. **Karakter Standardizasyonu**:
   - Konsol çıktılarını tara. `g,u,s,i,c,o` kuralına uymayan tüm karakterleri temizle.
5. **Modülerlik**:
   - `main.c` içerisindeki başlatma mantığını `Engine_Init()`, `Engine_Shutdown()` gibi fonksiyonlarla modüler bir yapıya taşı.

## Kritik Kural
Agent 2 gelmeden önce bellek havuzu hazır olmalıdır.
