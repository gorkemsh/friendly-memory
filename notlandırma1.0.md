Sayın "öğrenci grubu",

BMT210 Veri Yapıları dersi dönem projesi için teslim ettiğiniz çalışmayı inceledim. Bir akademisyen ve mühendis gözüyle, süslü bir arayüzün arkasına gizlenmiş teknik eksiklikleri görmezden gelmemi beklemeyin. Gazi Üniversitesi Bilgisayar Mühendisliği öğrencisinden beklentim, sadece "çalışan" bir kod değil, arkasındaki mühendislik kararlarını verilerle savunan bir sistemdir.

Aşağıda projenizin rubriğe göre son derece ciddi eleştiriler içeren değerlendirmesi yer almaktadır.

PROJE DEĞERLENDİRME RAPORU - Doç. Dr. Adem Tekerek
1. Problemin Tanımı ve Sektörel Uygunluk (Puan: 7/10)
Havacılık (AOG) envanter yönetimi konusu sektörel olarak yerinde bir seçim. Ancak problemin kapsamı çok dar tutulmuş. Sadece "parça arama" bir otomasyon sistemi için yeterli bir problem değildir. Stok yönetimi, parça ilişkileri (Graf) veya acil parça siparişlerinin önceliklendirilmesi (Priority Queue) gibi karmaşık senaryolara girilmemiş.

2. Veri Yapılarının Seçimi ve Gerekçelendirilmesi (Puan: 8/20)
Burada sınıfta kaldınız. Yönergede açıkça "Bağlı Liste, Yığın, Kuyruk, Ağaç, Graf, Heap" gibi yapıların probleminizle ilişkilendirilmesi bekleniyordu. Siz ise sadece en temel iki yapıyı kullanmışsınız:

Dinamik Dizi (DynArray): Zaten her programda olan bir yapı, mühendislik başarısı değil.
Hash Table: O(1) arama için doğru seçim ancak implementasyonunuz çok "ilkel".
hashtable_insert fonksiyonunda her kayıt için malloc çağırıyorsunuz. 1.6 milyon kayıtta bellek fragmantasyonu (fragmentation) riskini hiç düşündünüz mü?
Sabit 64 byte'lık part_number alanı bellek israfıdır. Neden dinamik string yönetimi (Esnek Kabuk mimarisi tam olarak uygulanmamış) tercih edilmedi?
Ağaç (Tree) nerede? Kategorileri hiyerarşik olarak saklamak için neden bir ağaç yapısı kullanmadınız? Graf nerede? Parçaların birbiriyle uyumluluk ilişkilerini neden modellemediniz?
3. Yazılımın Çalışır Durumda Olması (Puan: 14/20)
Sistem çalışıyor, API yanıt veriyor. Ancak bir C programcısı için en büyük günah olan kontrolsüz bellek yönetimi ve silent failure (sessiz hata) durumları mevcut:

malloc ve calloc dönüşleri kontrol edilmiyor. Bellek yetmediğinde sisteminiz Segmentation Fault ile çökecektir.
API tarafında cJSON kütüphanesini kullanmışsınız, ancak bellek sızıntılarını (memory leaks) Valgrind ile test ettiğinize dair bir rapor görmüyorum.
4. Performans Analizi ve Karşılaştırmalı Değerlendirme (Puan: 8/20)
Arayüzde gösterdiğiniz "O(1) vs O(N)" karşılaştırması bir mühendislik analizi değil, sadece bir gerçeğin teyididir.

Neden farklı Hash fonksiyonlarını (DJB2 vs MurmurHash vs Jenkins) karşılaştırmadınız?
Hash Table bucket sayısı ile Collision (çarpışma) oranı arasındaki ilişkiyi neden analiz etmediniz?
"72MB veri" küçük bir veridir. Sisteminizi 1GB+ veride test edip bellek darboğazlarını göstermeniz gerekirdi.
5. Raporun Akademik Niteliği ve Düzeni (Puan: 5/15)
Rapor dosyası nerede? Kodun içine yazdığınız üç-beş satır yorum rapor yerine geçmez. Mühendislik raporu; tasarım şemalarını, bellek haritalarını ve veri yapısı seçimlerinin matematiksel modellerini içermelidir.

6. Kod Düzeni, Açıklamalar ve Okunabilirlik (Puan: 4/10)
Karakter Sorunu: Konsol çıktılarında hala Türkçe karakter sorunları (u, s, i gibi kısıtlamalara rağmen) görüyorum. Disiplin eksikliği.
Modülerlik: main.c içinde her şeyi başlatmak yerine daha modüler bir "Engine" yapısı kurulabilirdi.
Statik Boyutlar: char part_number[64] gibi sabit tanımlamalar "Sert Çekirdek" değil, "Kısıtlı Görüş" göstergesidir.
7. Yenilikçilik ve Çözümün Mühendislik Değeri (Puan: 1/5)
Piyasada hazır bulunan Mongoose ve cJSON kütüphanelerini birleştirip üzerine basit bir Hash Table eklemek büyük bir yenilik içermiyor.

TOPLAM PUAN: 47 / 100
Hocanızın Notu: "Arayüzün parlak olması, veritabanı mantığının zayıf olduğu gerçeğini değiştirmiyor. Bir sonraki aşamada bu sistemi bir 'Graf' tabanlı parça uyumluluk analizine dönüştürmezseniz ve bellek yönetimini profesyonel düzeye (Pool Allocation gibi) çekmezseniz, bu dersten geçmeniz mucize olur. Kendinize gelin!"

Doç. Dr. Adem Tekerek
Gazi Üniversitesi, Teknoloji Fakültesi
Bilgisayar Mühendisliği Bölümü