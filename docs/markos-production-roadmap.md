# MarkOS Production Roadmap

Bu belge, MarkOS projesinin gerçek, kullanılabilir ve sürdürülebilir bir işletim sistemi seviyesine ulaşması için gerekli tüm katmanları ve sıralamayı açıklar.

## 1. Durum Özeti

MarkOS artık yalnızca öğretici bir çekirdek prototipi değildir. Repo içinde şu tip temel bileşenler mevcuttur:

- Bootloader ve protected mode giriş
- GDT / IDT / PIC temeli
- VGA text mode ekran çıktısı
- Klavye ve shell tabanı
- Paging, filesystem ve process taslakları
- Kullanıcı alanı örnekleri
- GitHub tabanlı paket repository / manifest / checksum / verification taslakları
- Mimari ve roadmap belgeleri

Bu yapı, MarkOS için güçlü bir altyapı oluşturmuştur. Ancak hâlâ üretim seviyesindeki bir işletim sistemi için gerekli olan kritik katmanlar eksiktir.

## 2. Gerçek Üretim Olarak Kalacak Katmanlar

Aşağıdaki katmanlar, MarkOS’un gerçek bir işletim sistemi haline gelmesini sağlar:

### 2.1 Bootloader ve güvenli önyükleme
- MBR / boot sector temeli
- kernel yükleme güvenilirliği
- boot parametreleri
- kernel verisi ve load adresi kontrolü
- ileride secure boot ve signature doğrulama için temel

### 2.2 Memory management
- paging systeminin tam çalışır olması
- page directory / page table yapısının doğru şekilde yönetimi
- memory allocator
- kernel heap ve user heap ayrımı
- page fault yönetimi
- MMU debugging ve memory map

### 2.3 Filesystem
- FAT32 veya ext2 benzeri temel dosya sistemi
- directory traversal
- file open/read/write/delete
- mountpoint yapısı
- inode table / file metadata
- block allocator
- filesystem integrity ve recovery

### 2.4 Process / task management
- process creation
- context switch
- scheduler
- process state machine
- system calls
- signal / IPC temeli
- process isolation

### 2.5 Userland ve shell
- gerçek shell interpreter ve komut engine
- kullanıcı komutları
- shell scripting temeli
- userspace programlar
- system call arayüzü

### 2.6 Package manager sistemi
- repo index güncelleme
- online cache yönetimi
- signed package verification
- checksum doğrulama
- package database
- rollback / upgrade
- install/uninstall lifecycle

### 2.7 Kernel içi entegrasyon
- package manager API
- runtime repo sync
- package registry
- kernel-side package list
- installer integration

## 3. Prototip Olarak Kalan Katmanlar

Aşağıdaki parçalar hâlâ daha çok prototip düzeyindedir ve üretim seviyesine çıkarılmalıdır:

- starter/kernel/paging.h ve paging taslağı
- starter/kernel/filesystem.h ve fs iskeleti
- starter/kernel/process.h ve process yönetim taslağı
- starter/pkg/repo_index.json örnek indeks dosyası
- starter/pkg/package_manager.py protokol akışı
- starter/pkg/verify_package.py doğrulama taslağı
- starter/userland/hello.c ve shell örnekleri
- rootfs / install root örnekleri

Bu unsurlar, çalışma mantığı gösterir; ama gerçek üretim için daha fazla güvenlik, doğrulama ve kapsülleme gerektirir.

## 4. Dosya Bazında Durum Analizi

### 4.1 Bootloader
- Mevcut dosya: `starter/boot.asm`
- Durum: yüksek oranda tamamlandı
- Geliştirilmesi gerekenler:
  - bootloader debug logları
  - daha güvenli disk yükleme kontrolü
  - kernel load validation
  - multi-boot / grub fallback yapısı

### 4.2 Kernel giriş ve ana çekirdek
- Mevcut dosyalar: `starter/entry.asm`, `starter/interrupts.asm`, `starter/kernel.c`
- Durum: tamamlanma oranı yüksek
- Geliştirilmesi gerekenler:
  - daha düzenli kernel modülleri
  - daha güvenli interrupt routing
  - gerçek sistem çağrıları
  - kernel logging ve debug API

### 4.3 GDT / IDT / PIC
- Mevcut dosyalar: `starter/interrupts.asm`, `starter/kernel.c`
- Durum: temel katman tamamlandı
- Geliştirilmesi gerekenler:
  - IRQ handler güvenliği
  - exception handling
  - timer interrupt ve scheduler trigger

### 4.4 Paging
- Mevcut dosya: `starter/kernel/paging.h`
- Durum: prototip düzeyi
- Geliştirilmesi gerekenler:
  - page fault handler
  - physical memory map
  - kernel/user split
  - page allocator ve freelist

### 4.5 Filesystem
- Mevcut dosya: `starter/kernel/filesystem.h`
- Durum: taslak seviyesinde
- Geliştirilmesi gerekenler:
  - gerçek FAT32/ext2 tasarımı
  - open/read/write/seek API
  - directory entries
  - inode metadata

### 4.6 Process management
- Mevcut dosya: `starter/kernel/process.h`
- Durum: temel taslak
- Geliştirilmesi gerekenler:
  - context switch
  - signal handling
  - process lifecycle
  - scheduler loop

### 4.7 Userland
- Mevcut dosyalar: `starter/userland/hello.c`, `starter/userland/shell.c`
- Durum: temel örnekler
- Geliştirilmesi gerekenler:
  - libc mini runtime
  - stdin/stdout/stderr
  - program loader
  - execve / fork / wait temeli

### 4.8 Package manager
- Mevcut dosyalar: `starter/pkg/package_manager.py`, `starter/pkg/repo_index.json`, `starter/pkg/verify_package.py`
- Durum: güçlü prototip
- Geliştirilmesi gerekenler:
  - signed repository metadata
  - package DB integrity
  - install/uninstall lifecycle
  - update and rollback support
  - kernel/boot integration

### 4.9 Docs ve roadmap
- Mevcut dosyalar: `docs/markos-complete-roadmap.md`, `docs/markos-architecture.md`
- Durum: doğru yönlendirme mevcut
- Geliştirilmesi gerekenler:
  - release planı
  - architecture decision records
  - contributor guideline
  - package security policy

## 5. Hangi Katmanlar Gerçek Üretim Olarak Yazılmalı?

Aşağıdaki bileşenler doğrudan üretim kalitesi için zorunludur:

1. Paging and memory allocator
2. FAT32-like filesystem
3. Process scheduler / context switch
4. System call layer
5. Signed package verification
6. Repository cache and auto-update mechanism
7. Package database and rollback support
8. Kernel package manager integration

Daha önce yazılan her şeyden önce, bunlar kritik hale gelir. Çünkü bunlar çekirdekten kullanıcı alanına kadar sistemin bütünlüğünü sağlar.

## 6. Hangi Kısım Hâlâ Prototip Kalacak?

Aşağıdakiler üretim için gerekli olsa da, şu aşamada daha çok prototip olarak bırakılabilir:

- Klasik shell komutları
- örnek package manifest dosyaları
- başlangıç repo indexleri
- örnek kullanıcı programları
- basic filesystem table
- basic task table

Bu unsurlar, temel işleyişi göstermekte faydalıdır; ama gerçek üretim için tam API ve güvenlik kontrolü eklenmelidir.

## 7. Geliştirme Sırası (Önerilen Akış)

### Aşama 1: Stabil kernel temel
- bootloader doğrulama
- protected mode geçiş
- GDT/IDT/PIC sağlama
- VGA ve keyboard stabilization
- interrupt güvenliği

### Aşama 2: Memory layer
- paging implementation
- allocator
- page fault handling
- kernel heap setup

### Aşama 3: Filesystem layer
- FAT32 or ext2-like filesystem driver
- block layout
- file metadata and directory structure
- fs mount/unmount

### Aşama 4: Scheduler and tasks
- process table
- context switch
- timers
- scheduler loop
- task states

### Aşama 5: User mode
- system calls
- user process loader
- program execution
- shell runtime

### Aşama 6: Package ecosystem
- signed repository metadata
- checksum validation
- package database
- install, remove, upgrade
- repo cache + auto-sync

### Aşama 7: Kernel integration
- package manager API
- runtime registry sync
- installer and update pipeline
- secure rollback

### Aşama 8: Release quality
- security hardening
- test suite
- documentation
- release automation

## 8. Package Manager ve Repo Entegrasyonu

MarkOS için package ecosystem yapısı şu şekilde bağlanmalıdır:

- `starter/pkg/repo_index.json` -> package listesi
- `starter/pkg/package_manager.py` -> install / list / update logic
- `starter/pkg/verify_package.py` -> signed package validation
- SQLite package DB -> installed package tracking
- kernel API -> package registry read/write
- GitHub release assets -> actual package downloads

Bu katmanlar birlikte çalıştığında, MarkOS’un paket sistemi gerçek bir dağıtım ekosistemine dönüşür.

## 9. En Kritik Kırılma Noktası

En büyük kırılma, “çekirdek çalışıyor” ile “gerçek kullanıcı odaklı OS çalışıyor” arasındaki farktır.

Bu boşluğu kapatan ana bileşenler:

- paging
- filesystem
- scheduler
- system calls
- package verification
- installer

Bu bileşenler yapıldığında proje artık sadece başlangıç projesi değil, gerçek işletim sistemi altyapısı olur.

## 10. Son Hedef

MarkOS’un son hedefi şudur:

- Linux bağımlılığı olmayan kendi çekirdeği
- açık kaynak ve güvenli mimari
- GitHub tabanlı paket repository yönetimi
- kullanıcı dostu shell ve userspace
- güvenli kurulum ve güncelleme akışı
- kernel içi paket yönetiminin entegrasyonu

Bu hedefe ulaşmak için gerekli tüm teknik katmanlar proje içinde artık tanımlanmıştır.

## 11. Önerilen Sonraki Adım

Bir sonraki commit setinde şu dosyalar öncelikli olarak eklenmelidir:

- `starter/kernel/memory.h` ve `starter/kernel/memory.c`
- `starter/kernel/fs_fat32.h` ve `starter/kernel/fs_fat32.c`
- `starter/kernel/scheduler.h` ve `starter/kernel/scheduler.c`
- `starter/kernel/syscall.h`
- `starter/userland/loader.c`
- `starter/pkg/repository_sync.py`
- `starter/pkg/installer.py`
- `starter/pkg/rollback.py`
- `starter/kernel/package_registry.h`

Bu dosyalar eklendiğinde MarkOS, gerçek üretim seviyesine en yakın duruma gelecek ve tek bir tutarlı OS tasarımı elde edilecektir.

## 12. Kısa Sonuç

MarkOS artık temel yapıya sahiptir; ancak gerçek OS olma yolunda kritik katmanlar eksik. Bu eksik katmanların tamamlanmasıyla proje, öğrenme ve demo aracı olmaktan çıkarak güvenli, sürdürülebilir ve kullanıcı odaklı bir işletim sistemi prototipine dönüşür.

Bu roadmap, çalışacak şekilde ilerlenmesi gereken en net ve uygulanabilir planı sunar.
