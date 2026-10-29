# MarkOS Complete Roadmap

Bu belge, repo içindeki eksik ama gerekli parçaları tamamlamaya yönelik gerçek planı anlatır.

## Tamamlanan Katmanlar

- bootloader
- protected mode kernel
- GDT / IDT / PIC
- VGA output
- keyboard input
- shell temel komutları
- package index proto
- checksum verification
- package installation prototype

## Yeni Eklenen Katmanlar

- paging: temel page mapping yönetimi
- filesystem: basit dosya tablosu tasarımı
- process model: task ve PID iskeleti
- userspace applications: hello ve shell
- signed package verifier
- repository metadata ve cache akışı

## Sonraki Geliştirme Adımları

- FAT32 veya ext2 dosya sistemi tam uygulaması
- real kernel memory allocator
- user-mode process execution
- secure package signing and install verification
- GitHub repo auto-update and online cache sync
- package DB + kernel API integration

## Hedef

MarkOS, Linux bağımlılığı olmayan, kendine yeten, açık kaynak ve geliştirilebilir bir işletim sistemi prototipi olma yolunda ilerlemektedir.
