# MarkOS ekosistemi

## Hedef

MarkOS; Linux veya Windows API'lerine bağlı olmayan, bağımsız çekirdeği, kendi kullanıcı alanı araçları ve paket ekosistemi olan özgür bir masaüstü işletim sistemi hedefler.

Bu belge bir ürün bütünlüğü iddiası değildir. Sürüm 2026.0.3, QEMU'da açılan çekirdek prototipidir. Masaüstü, oyun uyumluluğu, sürücü desteği ve günlük kullanım henüz tamamlanmamıştır.

## Ekosistem katmanları

- **Çekirdek:** GDT, IDT, PIC, PS/2 klavye, fiziksel sayfa yöneticisi ve temel shell.
- **Sistem API'leri:** Şu sürümde yalnızca plan aşamasındadır.
- **Dosya sistemi:** Başlık ve taslak seviyesinde; gerçek FAT32/ext2 uygulaması yapılmalıdır.
- **Kullanıcı alanı:** Bağımsız örnekler ve shell taslakları.
- **Paket sistemi:** `.pkg` manifest, checksum ve doğrulama prototipi.
- **GitHub entegrasyonu:** Release, artifact ve kaynak doğrulama; yayın yetkisi açıkça onaylanmış anahtarla yapılmalıdır.
- **MarkOsViewCode entegrasyonu:** Yalnızca belgeleme ve kaynak senkronizasyonu için API sözleşmesi eklenmelidir. Uygulama anahtarları veya erişim tokenları kaynak koduna konmamalıdır.

## Güvenlik ilkeleri

- Varsayılan olarak en az yetki ve varsayılan ağ reddi.
- Özel kriptografi yerine denetlenmiş özgür kütüphaneler.
- Kernel modları, sürücü sınırları ve kullanıcı servileri ayrı tutulur.
- İmzalı yayın ve imzalı paket; checksum tek başına güven kökü sayılmaz.
- Tüm kritik hata ve güvenlik olayları denetlenebilir biçimde kaydedilir.
- CI, yalnızca derleme ve imaj bütünlüğünü kanıtlar; güvenlik sertifikası veya penetrasyon kanıtı değildir.

## Kabul ölçekleri

Bir sürümün kullanıcı odaklı ekosistem sayılması için şunlar gerekir:

1. Temiz sistemden tekrarlanabilir build.
2. QEMU'da ve gerçek donanımda boot.
3. Çalışan bellek, dosya sistemi ve süreç API'leri.
4. Masaüstü oturumu ve temel kullanıcı uygulamaları.
5. Paket kurma, kaldırma, güncelleme ve geri alma.
6. Ağ olmadan ve varsayılan güvenli ağ politikalarıyla çalışan taban.
7. Bağımsız güvenlik incelemesi ve açık olarak yayımlanmış kalıcı testler.
