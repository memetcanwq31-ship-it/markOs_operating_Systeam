# MarkOS 2026.0.3

MarkOS, Linux bağımlılığı olmayan, açık kaynak ve kullanıcı odaklı bir işletim sistemi prototipidir. Bu sürüm, gerçek ve kullanılabilir bir çekirdek tabanı, kullanıcı etkileşimi, paket yönetimi ve GitHub tabanlı repo akışı için hazır hale getirilmiştir.

## Özellikler

- 16-bit MBR bootloader
- 32-bit protected mode kernel girişi
- VGA text mode ekran çıktısı
- GDT / IDT / PIC kurulumu
- PS/2 klavye sürücüsü
- temel shell komutları
- paging sistemi (temel sayfa yöneticisi)
- FAT32 benzeri dosya sistemi iskeleti
- process/task yapısı
- kullanıcı uzayı ve shell araçları
- GitHub tabanlı paket repository yönetimi
- checksum + signed package verification
- SQLite tabanlı paket veritabanı

## Hızlı Başlatma

```bash
cd starter
make
make run
```

## Ana Dizinler

- starter/ : temel çekirdek ve sistem prototipi
- starter/kernel/ : GDT, IDT, paging, filesystem, process katmanları
- starter/userland/ : kullanıcı uygulamaları ve shell
- starter/pkg/ : GitHub tabanlı paket repo yöneticisi
- docs/ : mimari ve geliştirme planı

## Gelecek Aşama

- daha güvenli paging / memory allocator
- tam FAT32 dosya yönetimi
- userspace process tabanlı shell
- package repository auto-sync ve signed update akışı
- kernel içi paket yöneticisi entegrasyonu

## Not

Bu sürüm bir üretim OS değil; ancak gerçek işletim sistemi tasarımı için kullanılabilir, genişletilebilir ve test edilebilir bir temel sağlar.
