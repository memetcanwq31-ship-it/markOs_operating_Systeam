# MarkOS 2026.0.1

MarkOS, Linux bağımlılığı olmayan, açık kaynak ve kullanıcı odaklı bir işletim sistemi prototipidir. Bu sürüm, gerçekte çalıştırılabilir bir başlangıç çekirdeği ve güvenli paket yönetim akışı için hazırlanmıştır.

## Özellikler

- 16-bit bootloader
- 32-bit protected mode çekirdek giriş noktası
- VGA text mode ekrana yazdırma
- GDT / IDT / PIC kurulumu
- PS/2 klavye desteği
- temel iç shell komutları
- GitHub tabanlı paket listesi ve kurulum protokolü
- açık kaynak geliştirme modeli

## Hızlı başlatma

```bash
cd starter
make
make run
```

## Yapı

- `boot.asm` : MBR bootloader
- `entry.asm` : kernel giriş noktası
- `interrupts.asm` : interrupt ve GDT/IDT asm stubs
- `kernel.c` : çekirdek mantığı, VGA, keyboard, shell
- `linker.ld` : ELF bağlantı dosyası
- `pkg/` : GitHub tabanlı paket yönetimi

## Not

Bu sürüm, tamamen üretim seviyesindeki bir işletim sistemi değil; fakat kullanıcı odaklı, test edilebilir, geliştirilmesi mümkün bir çekirdek prototipidir. GDT, IDT, paging, dosya sistemi ve kullanıcı modu üzerine inşa edilerek ilerletilebilir.
