# MarkOS uzaktan yönetim güvenlik politikası

Bu, gelecekteki MarkOS SSH servisinin kabul kriteridir; mevcut sistemde çalışan bir SSH sunucusu bulunduğu anlamına gelmez.

## Başlangıç durumu

- SSH servisi kurulu/etkin değil.
- Gelen ağ trafiği varsayılan olarak reddedilir.
- Yönetici servisi açıkça etkinleştirmedikçe hiçbir yönetim portu dinlenmez.

## SSH etkinleştirme önkoşulları

1. TCP/IP ve ağ sürücüleri güvenlik testlerinden geçmeli.
2. Kullanıcı hesapları, dosya izinleri, ayrıcalık düşürme ve audit log hazır olmalı.
3. Lisansı incelenmiş, özgür ve denetlenebilir SSH/kriptografi uygulaması seçilmeli; özel kripto yazılmamalı.
4. Paket ve sunucu yapılandırması imzalı güncelleme zinciriyle dağıtılmalı.
5. Testler izole VM ağında ve her release öncesinde tekrarlanmalı.

## Politika gereksinimleri

- Anahtar tabanlı doğrulama; parola ile uzaktan giriş kapalı.
- Root/admin hesabı ile doğrudan uzaktan oturum kapalı.
- Anahtar başına kullanıcı yetkilendirmesi; gereksiz hesaplar reddedilir.
- Bağlantı ve kimlik doğrulama denemeleri hız sınırlı ve denetlenir.
- Servis yalnızca açıkça izin verilen arayüz/adreslerde dinler.
- Kullanıcıya host anahtarının parmak izini güvenilir kanaldan doğrulama talimatı gösterilir.
- Özel host anahtarı cihazdan çıkarılmaz ve loglanmaz.
- SSH kapatıldığında port dinleyicisinin gerçekten kapandığı doğrulanır.

## Yönetici uyarısı

İnternete açık SSH servisi saldırı yüzeyini artırır. Yalnızca gerekli olduğunda açın; yönetim ağı/VPN veya adres izin listesiyle sınırlandırın, yazılımı güncel tutun ve logları izleyin. Bu politika tek başına güvenlik garantisi değildir.
