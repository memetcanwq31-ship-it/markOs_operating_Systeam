# MarkOS Özel Üst Seviye Güncellemesi — 31 Mart 2027

**Özel hedef tarihi:** 31 Mart 2027

Bu tarih, mevcut prototip katmanlarının yeni bir ana sürüm tasarımıyla tamamen yenilenmesi için özel güncelleme başlangıcıdır.

## Güncelleme amacı

- Çalışan, bağımsız ve Linux/Windows çekirdeklerinden bağımsız MarkOS ekosistemi.
- Eski prototip dosya yığınları, taslaklar ve yarım uygulamalar yeni mimariye taşınmadan önce temizlenecek.
- Masaüstü deneyimi, paket sistemi, güncelleme, kullanıcı alanı, dosya sistemi, sürücüler, ağ ve güvenlik katmanları üretim kabul kapılarından geçecek.
- GitHub ve MarkOsViewCode entegrasyonları en az yetki ve açık onayla yapılacak.
- Güvenlik için varsayılan kapalı ağ, imzalı yayın, ayrıcalık sınırları ve güvenli güncelleme zorunlu olacak.

## Yeniden yapılandırma ilkeleri

1. Eski dosyalar tek dosya tek commit temizliğiyle değil, yeni sürümün mimari kabulü tamamlanınca hedefli biçimde kaldırılacak.
2. Her taşınan bileşen için çalıştırılabilir test, boot testi veya API testi bulunacak.
3. Çalışmayan özellik “tamamlandı” olarak gösterilmeyecek.
4. Masaüstü ve kullanıcı deneyimi; çekirdek, bellek, dosya sistemi ve süreç yönetimi stabilize edilmeden UI ile maskelenmeyecek.
5. Oyun, eğitim ve siber güvenlik kullanım senaryoları ayrı test profillerinde doğrulanacak.
6. Hiçbir gizli anahtar, token veya kişisel erişim bilgisi depoya eklenmeyecek.

## 31 Mart 2027 başlangıç işi

- Yeni sürüm dalı oluşturmak.
- Uygun olmayan prototip dosyaları ve çift katalogları kaldırmak.
- Yeni sürüm mimarisini ve paket sürümlerini belgelemek.
- Temiz sistemde derleme ve QEMU boot kabulünü çalıştırmak.
- Kernel, masaüstü, güncelleme ve güvenlik milestone'larını açmak.
