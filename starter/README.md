# MarkOS Starter

MarkOS 2026.0.1

Bu klasör, Linux bağımlılığı olmayan, tamamen açık kaynak ve C + Assembly tabanlı canlı bir başlangıç çekirdeği prototipi sunar.

Amaç:
- Bootloader ve kernel ayrımı
- C tabanlı çekirdek mantığı
- Assembly ile düşük seviye sistem girişleri
- QEMU ile test edilebilir canlı geliştirme ortamı
- Gelecekte GDT, IDT, paging, keyboard, filesystem, shell ve kullanıcı modu için temel altyapı

## Hızlı başlangıç

```bash
cd starter
make
make run
```

## Sürüm

- 2026.0.1
- Durum: canlı geliştirme başlangıcı

## Yapı

- `boot.asm` : 16-bit MBR bootloader
- `entry.asm` : 32-bit kernel giriş noktası
- `kernel.c` : temel VGA çekirdek ekranı
- `linker.ld` : ELF bağlantı dosyası
- `Makefile` : derleme ve çalıştırma
- `VERSION` : sürüm numarası

## Not

Bu prototip, MarkOS’un gerçek üretim çekirdeği değildir; fakat canlı geliştirme için temel, test edilebilir ve genişletilebilir bir iskelet sağlar.
