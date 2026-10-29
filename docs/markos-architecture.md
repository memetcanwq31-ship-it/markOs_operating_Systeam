# MarkOS architecture

Bu belge, repo içindeki MarkOS yapısını ve kullanım amacını açıklar.

## Temel katmanlar

1. Bootloader
   - MBR tarzı 16-bit yükleyici
   - kernel'i diskten okur ve protected mode'a geçer

2. Kernel
   - VGA text mode
   - GDT/IDT/PIC
   - keyboard + shell

3. Userspace / tools
   - minimal shell
   - paket yönetimi
   - kolay genişletilebilir komut altyapısı

4. Package ecosystem
   - GitHub release assets
   - manifest + checksum
   - repo index + install database

## Gelecek sürüm adımları

- paging
- filesystems
- multi-process scheduler
- userspace daemons
- signed package repository
- secure boot + package verification
