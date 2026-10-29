# MarkOS Paket Sistemi

Bu klasör, MarkOS için açık kaynak ve güvenli bir paket ekosisteminin temelini oluşturur.

## Paket formatı

MarkOS paketleri `.pkg` uzantılıdır. Her paket tek bir arşiv olarak gelir ve şu içerikleri taşır:

- manifest.json
- package files
- SHA256 checksum
- signature file

## Paket yapısı

- `manifest.json` : paket bilgileri
- `manifest.sign` : imza dosyası
- `repo_key.pem` : imza doğrulama anahtarı
- `package_manager.py` : yükleme ve doğrulama aracı

## Kullanım

```bash
python3 package_manager.py list --repo memetcanwq31-ship-it/markOs_operating_Systeam --tag v2026.0.1
python3 package_manager.py install --repo memetcanwq31-ship-it/markOs_operating_Systeam --tag v2026.0.1 --asset markos-core.pkg --root ./rootfs
python3 package_manager.py verify --manifest ./manifest.json --signature ./manifest.sign --key ./repo_key.pem
```

## Amaç

- `.pkg` paket formatı kullanmak
- signed package verification
- checksum doğrulama
- GitHub release tabanlı dağıtım
- bağımsız ve güvenli kurulum akışı

## Not

Bu örnek, üretime yakın bir mimari için güçlü bir temel oluşturur. Geliştirme ilerledikçe bu katman, repo cache, rollback, update listesi ve kernel içi paket entegrasyonuna genişletilecektir.
