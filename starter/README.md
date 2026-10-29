# MarkOS Starter

Bu klasör, MarkOS için Linux bağımlılığı olmayan, tamamen açık kaynak ve C + Assembly tabanlı minimal bir başlangıç iskeleti sunar.

Amaç:
- Bootloader + kernel ayrımı
- Basit VGA çıktısı
- C ile çekirdek mantığı
- Assembly ile düşük seviye giriş
- QEMU ile test edilebilir çalışma ortamı

## Hızlı derleme

```bash
cd starter
make
make run
```

## Yapı

- `boot.asm` : MBR bootloader
- `entry.asm` : 32-bit kernel giriş noktası
- `kernel.c` : temel çekirdek yazısı
- `linker.ld` : ELF bağlantı dosyası
- `Makefile` : derleme ve çalıştırma betiği

## Not

Bu dizin, MarkOS'un ilk çalışan çekirdek prototipini temsil eder. Buradan GDT, IDT, paging, keyboard driver, dosya sistemi ve shell katmanları eklenmeye başlanır.
