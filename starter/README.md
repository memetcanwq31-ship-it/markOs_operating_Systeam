# MarkOS 2026.0.1

MarkOS, Linux bağımlılığı olmayan, tamamen açık kaynak ve C + Assembly tabanlı canlı geliştirme prototipidir.

## Durum

Bu sürüm, canlı kernel prototipi olarak hazırlanmıştır. Bootloader, GDT/IDT, PIC, klavye sürücüsü ve temel shell arayüzü sunar.

## Hızlı başlangıç

```bash
cd starter
make
make run
```

## Özellikler

- 16-bit MBR bootloader
- 32-bit kernel giriş noktası
- VGA text mode çıktı
- Global Descriptor Table (GDT)
- Interrupt Descriptor Table (IDT)
- PIC remap
- klavye giriş desteği
- temel komut tabanlı shell
- QEMU ile test edilebilir disk imajı

## Sonraki adım

- paging
- filesystem
- user mode
- package manager
- advanced shell commands
