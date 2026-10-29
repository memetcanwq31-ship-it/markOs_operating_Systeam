# MarkOS 2026.0.1 Başlangıç Düzeyi Canlı Çekirdek

Bu belge, MarkOS’un canlı geliştirme başlangıç aşamasını açıklar.

## Hedefler

- Linux bağımlılığı yok
- Açık kaynak ve özgür bir temel tasarım
- C + Assembly ile işletim sistemi çekirdeği
- Bootloader + kernel + test ortamı

## Mevcut Durum

Bu sürüm, canlı demo hedefiyle hazırlanmış bir minimal çekirdek prototipidir.

### Özellikler

- 16-bit bootloader
- 32-bit kernel giriş noktası
- VGA yazı modu çıktısı
- QEMU ile çalıştırılabilir disk imajı

### Sonraki aşamalar

- GDT kurulumu ve kod veri segmenti performansı
- IDT / interrupt yönetimi
- timer ve keyboard driver
- Paging sistemi
- basit shell
- dosya sistemi ve paket yönetimi
