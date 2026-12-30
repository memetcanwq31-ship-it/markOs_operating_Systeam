# MarkOS Türkiye 

MarkOS , Linux bağımlılığı olmayan, tamamen açık kaynak, özgür ve bağımsız bir işletim sistemi ekosistemidir.

Amaç:
- Windows/Pardus benzeri kullanıcı deneyimi
- Linux’a bağımlı olmadan kendi çekirdeğini kurmak
- kendi paket sistemi ve güvenlik modeli oluşturmak
- Türkiye için Türkçe, yerli ve güvenli bir işletim sistemi ekosistemi sunmak

Bu proje, yerli ve özgür bir işletim sistemi fikrini hayata geçirmek için tasarlanmıştır. İçerik, bootloader, çekirdek, dosya sistemi, paket yönetimi, kullanıcı arayüzü, güvenlik ve güncelleme katmanlarını kapsar.

Temel ilkeler:
- açık kaynak
- özgür yazılım
- tamamen bağımsız mimari
- Linux, BSD veya Windows API’ye bağlı değil
- C + Assembly ile düşük seviye temel
- GitHub tabanlı signed paket sistemi
- Türkiye odaklı Türkçe kullanıcı deneyimi

## Hedefler

- kendi çekirdeği ve temel sistem katmanları
- kendi dosya sistemi yapısı
- kullanıcı dostu shell ve uygulama ortamı
- güvenli ve imzalı paket yönetimi
- GitHub release tabanlı dağıtım modeli
- güvenli kurulum ve güncelleme akışı
- yerli ve Türkçe kullanıcı deneyimi

## Temel yapı

- boot/ : bootloader ve önyükleme katmanı
- kernel/ : çekirdek, GDT/IDT/PIC, bellek ve süreç yönetimi
- fs/ : dosya sistemi ve veri taşıma katmanı
- userspace/ : shell, uygulamalar, dosya yöneticisi ve araçlar
- desktop/ : masaüstü ortamı, tema ve kullanıcı arayüzü
- pkg/ : .pkg paket sistemi ve signed repo yönetimi
- security/ : imza doğrulama, izinler ve güvenlik
- installer/ : live ISO ve kurulum akışı
- docs/ : mimari, ölçeklenebilirlik ve kullanım bilgileri

## Paket sistemi

Proje, tek paket formatı olarak `.pkg` kullanır.

Neden `.pkg`?
- `mkg` veya benzeri kısa adlar, üretim ve açıklık açısından daha az net ve daha az profesyonel görünür.
- `.pkg` daha anlaşılır, standart ve daha sürdürülebilir bir format sağlar.

Paket sisteminin temel özellikleri:
- signed manifest
- SHA256 checksum
- GitHub release tabanlı indirme
- install / remove / update / rollback
- güvenli repo cache ve doğrulama

## Hızlı kullanım

```bash
cd pkg
python3 package_manager.py list --repo memetcanwq31-ship-it/markOs_operating_Systeam --tag v2026.0.3
python3 package_manager.py install --repo memetcanwq31-ship-it/markOs_operating_Systeam --tag v2026.0.3 --asset markos-core.pkg --root ./rootfs
python3 package_manager.py verify --manifest ./manifest.json --signature ./manifest.sign --key ./repo_key.pem
```

## Not

Bu proje, üretim seviyesine yakın bir ekosistem tasarımını hedefler. Ama henüz çekirdek ve kullanıcı alanı katmanları tamamen üretime hazır değildir. Bu repo, temel tasarımı, üretim planını ve paket ekosistemini oluşturur.

MarkOS TR, Kali Linux’a inat değil; Kali Linux gibi araç odaklı değil, kendi özgür ve bağımsız ekosistemini kurmaya odaklıdır.

## Lisans

GPL-3.0 ile lisanslanmıştır. Daha fazla bilgi için LICENSE dosyasına bakınız.
