# MarkOSSecurity 3.9 — güvenlik kapısı tasarımı

**Durum: tasarım belgesi; çalışan güvenlik ürünü değildir.** MarkOS şu an gerçek ağ yığını, sürücüleri ve kullanıcı alanı olmadığı için bu belge bir güvenlik özelliğinin uygulanmış olduğu anlamına gelmez.

## Amaç

MarkOS sistemlerine yetkisiz ağ erişimini azaltmak; ağ servisi açılmadığında dışarıdan erişimi varsayılan olarak kapalı tutmak; yönetim erişimini açıkça yetkilendirilmiş kişilerle sınırlandırmak.

Hiçbir güvenlik kapısı izinsiz erişimi kesin olarak engelleme garantisi veremez. Güvenlik; çekirdek, ağ yığını, sürücüler, yapılandırma, güncellemeler ve işletim süreçlerinin birlikte test edilmesine bağlıdır.

## Güven sınırları

1. **Boot ve imaj:** önyükleme girdileri ve yayınlanan imajlar imzalanmalı; imza güven kökü ayrı ve çevrimdışı korunmalı.
2. **Kernel:** bellek güvenliği, hata/istisna yönetimi, izinler ve audit kayıtları tamamlanmadan ağ hizmeti açılmamalı.
3. **Ağ katmanı:** TCP/IP, yönlendirme ve filtreleme kuralları ayrı modüller olmalı; bağlantı kurulurken ve paket başına tutarlı şekilde uygulanmalı.
4. **Servisler:** SSH, çekirdek içine gömülmüş bir özellik değil, ayrıcalığı azaltılmış kullanıcı alanı servisi olmalı.
5. **Paketler:** yalnızca güvenilir anahtarlarla doğrulanmış imzalı paketler kurulmalı; checksum tek başına yayıncı kimliğini doğrulamaz.

## Güvenli varsayılanlar

- Gelen bağlantılar varsayılan olarak reddedilir.
- Gereksiz ağ servisleri kapalı kalır.
- SSH yalnızca yönetici açıkça etkinleştirdiğinde, yönetim arayüzünde dinler.
- Güvenlik duvarı erişim kontrolü SSH kimlik doğrulamasının yerine geçmez.
- Yönetim hesabı ayrıcalıksız başlar; ayrıcalık yükseltme açıkça yetkilendirilir ve denetlenir.
- Oturum açma denemeleri sınırlandırılır; başarısızlıklar ve yapılandırma değişiklikleri denetim kaydına alınır.
- Yönetim anahtarları ve özel anahtarlar kaynak koduna, paketlere veya loglara konmaz.
- Uzak yönetim açılmadan önce güncelleme ve kurtarma yöntemi test edilir.

## Uygulama aşamaları / kabul kapıları

### A — Ağ altyapısı

- NIC sürücü modeli, Ethernet ve IPv4/IPv6 gereksinimleri belgelenir.
- Paket ayrıştırıcıları uzunluk/sınır kontrolleri ve bozuk paket testleriyle doğrulanır.
- Filtreleme için durum takibi, kaynak/port eşleştirme ve varsayılan reddetme tasarlanır.
- Döngüsel/bozuk paketlerin kernel çökmesine yol açmadığı test edilmeden servis açılmaz.

### B — Güvenlik kapısı

- Yönetim komutu ile kural listesi yalnızca yetkili kullanıcı tarafından değiştirilebilir.
- Başlangıç yapılandırması hatalı veya imzasız ise güvenli kapalı durumda kalır.
- Kural değişiklikleri atomik uygulanır; eski bilinen-iyi yapılandırmaya geri dönüş bulunur.
- IPv4/IPv6, parçalı paket, yanlış bayrak, bağlantı sınırı ve kaynak sahteciliği testleri gerekir.

### C — SSH sunucusu

SSH, protokol kütüphanesi, sağlam kriptografi, TCP ve kullanıcı/izin altyapısı hazır olduktan sonra eklenir. Kendi kriptografik algoritmalarımızı icat etmeyeceğiz; denetlenmiş, özgür bir uygulama/kütüphane için lisans ve taşınabilirlik incelemesi yapılır.

İlk sürüm için güvenli politika:

- parola ile uzaktan giriş kapalı; anahtar tabanlı kimlik doğrulama
- root/doğrudan yönetici hesabıyla uzaktan giriş kapalı
- güçlü, güncel anahtar algoritmaları ve anahtar doğrulaması
- izin verilen hesaplar/anahtarlar açıkça tanımlı
- bağlantı ve kimlik doğrulama hız sınırı; kısa zaman aşımı
- yönetim ağına veya açıkça izin verilen adreslere sınırlandırma
- host anahtarları ilk kurulumda güvenli biçimde üretilir ve korunur
- güncel olmayan algoritmalar reddedilir; yapılandırma değişiklikleri kayda alınır

### D — Test ve yayın

- QEMU'da ağsız başlangıç: port dinlenmediği doğrulanır.
- İzole sanal ağda izinli ve reddedilen bağlantı senaryoları test edilir.
- SSH testleri: yanlış anahtar, izinsiz kullanıcı, root girişi, tekrar deneme sınırı ve servis kapatma.
- Güvenlik regresyon testleri her CI build'inde çalışır.
- Bağımsız kod incelemesi ve güvenlik incelemesi olmadan “üretime hazır” etiketi verilmez.

## Türkiye odaklı kullanım

Yönetim arayüzü ve kayıtlar Türkçe olabilir. Güvenlik kararları ise yerel dile bağlı olmamalı; açık belgelenmiş, denetlenebilir ve kullanıcı tarafından kontrol edilebilir olmalıdır. Bu tasarım belirli bir kurum veya ülkeye özel arka kapı ya da gizli erişim içermez.

## Gerçek durum

MarkOSSecurity 3.9 bu commit ile **tasarım/plan adı** olarak belgelenmiştir. Çalışan firewall, TCP/IP yığını veya SSH sunucusu eklendiği iddia edilmemektedir. Bunlar temel OS bileşenleri tamamlanıp sanal makinede test edildikçe ayrı ve doğrulanabilir değişikliklerle uygulanmalıdır.
