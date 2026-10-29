MarkOS 2026.0.1 package manager

Bu bölüm, GitHub tabanlı paket indirme ve kurulumu için başlangıç düzeyinde bir arayüz sunar.

Özellikler:
- repo index listesi
- checksum doğrulama
- arşiv çıkarma ve kurulum
- SQLite tabanlı kayıt

Kullanım:

```bash
cd starter/pkg
python3 package_manager.py list --index starter/pkg/repo_index.json
python3 package_manager.py install markos-core --index starter/pkg/repo_index.json --root starter/pkg/rootfs
python3 package_manager.py db --db starter/pkg/packages.db
```
