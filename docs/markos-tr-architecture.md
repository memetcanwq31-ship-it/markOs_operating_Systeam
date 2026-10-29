# MarkOS TR Architecture

MarkOS TR, tamamen özgür, bağımsız ve açık kaynak bir işletim sistemi ekosistemidir. Bu belge, ürünün nasıl tasarlandığını ve hangi katmanların üretim seviyesine yakın olduğunu açıklar.

## Temel hedef

- Linux bağımlılığı yok
- Windows benzeri kullanım deneyimi
- Pardus benzeri güvenlik ve kurulum hissi
- kendi çekirdeği, kendi dosya sistemi, kendi paket sistemi
- Türkiye için Türkçe odaklı ve yerli tasarım

## Mimari katmanları

### 1. Bootloader
- BIOS + UEFI desteği
- güvenli kernel yükleme
- boot parametreleri
- disk doğrulama ve boot logları

### 2. Kernel
- x86_64 öncelikli çekirdek
- protected mode ve düşük seviye kontrol
- GDT / IDT / PIC
- paging ve bellek yönetimi
- scheduler ve process model
- driver framework

### 3. Filesystem
- MarkFS: özel dosya sistemi
- FAT32 uyumluluğu
- directory traversal
- file create/open/read/write/delete
- metadata ve dosya izinleri

### 4. Userspace
- shell
- dosya yöneticisi
- terminal
- uygulama başlatıcı
- ayarlar aracı
- temel yardımcı programlar

### 5. Desktop
- panel
- masaüstü yöneticisi
- iletişim kutuları
- tema sistemi
- Türkçe locale
- yerel uygulama içeriği

### 6. Package system
- `.pkg` paket formatı
- signed manifest
- SHA256 checksum
- GitHub release tabanlı dağıtım
- install / remove / update / rollback
- repo cache ve package DB

### 7. Security
- package signature verification
- rollback support
- permissions and user roles
- audit logs
- secure installer flow

## Üretim sırası

1. bootloader ve çekirdek temeli
2. memory management ve paging
3. filesystem ve mount sistemi
4. process scheduler ve syscall katmanı
5. userspace ve shell
6. signed package ecosystem
7. desktop layer
8. installer, ISO ve güvenli güncellemeler

## Son hedef

MarkOS TR, tek başına çalışan, güvenli, özgür ve bağımsız bir yerli işletim sistemi ekosistemidir. Kullanıcıya güçlü bir deneyim sunarken, açık kaynak ve bağımsız mimari ilkeleriyle çalışır.

Bu proje, Kali Linux’a karşı bir rakip değil; kendi ekosistemini kuran özgür bir alternatif olarak tasarlanmıştır.
