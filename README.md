# Kütüphane Yönetim Sistemi (C)

Kitap envanterini ve ödünç işlemlerini yöneten, rol tabanlı yetkilendirmeye sahip bir komut satırı uygulaması. Veriler bağlı listelerde tutulur ve program kapanırken metin dosyalarına kaydedilir.

*A command-line library management system in C with role-based access, linked-list data structures and file persistence.*

## Özellikler

- **Rol tabanlı erişim:** Yönetici, personel ve öğrenci rollerinin her biri yalnızca kendi yetkisindeki işlemleri görür ve yapabilir.
- **Envanter yönetimi:** Kitap ekleme, stok ve raf konumu güncelleme, silme ve listeleme.
- **Arama ve filtreleme:** ISBN ile tam eşleşme, kitap adı veya yazara göre kısmi eşleşme.
- **Ödünç ve iade:** Stok kontrolü, iade tarihi kaydı ve gecikme bildirimi.
- **Raporlama:** Toplam stok ve en çok ödünç alınan kitap.
- **Kalıcı veri:** Kitaplar `kutuphane.txt`, ödünç kayıtları `odunc_kayitlari.txt` dosyasında saklanır.

## Kullanılan yapılar

| Yapı | Kullanım |
| --- | --- |
| Tek yönlü bağlı liste | Kitap envanteri ve ödünç kayıtları |
| Dinamik bellek (`malloc` / `free`) | Kayıt ekleme ve silme |
| Dosya G/Ç (`fopen`, `fgets`, `sscanf`) | Verileri `;` ile ayrılmış metin dosyalarına yazma ve okuma |

## Derleme ve çalıştırma

```bash
gcc -Wall -o kutuphane main.c
./kutuphane
```

Program, çalıştırıldığı klasördeki `kutuphane.txt` ve `odunc_kayitlari.txt` dosyalarını okur; dosyalar yoksa oluşturur.

## Deneme hesapları

| Rol | Kullanıcı | Şifre | Yetkiler |
| --- | --- | --- | --- |
| Yönetici | `admin` | `123` | Tüm işlemler ve raporlama |
| Personel | `personel` | `456` | Ekleme, güncelleme, listeleme, arama, ödünç ve iade |
| Öğrenci | `ogrenci` | `789` | Listeleme, arama, ödünç ve iade |

Hesaplar yalnızca deneme amaçlıdır ve kodun içinde sabit olarak tanımlıdır.

## Veri biçimi

```text
kutuphane.txt       ISBN;Ad;Yazar;Yayınevi;Yıl;Stok;Konum;ÖdünçSayısı
odunc_kayitlari.txt ISBN;KullanıcıID;İadeTarihi;GecikmeGün
```

## Geliştirme fikirleri

- Şifrelerin kod yerine özetlenmiş (hash) olarak bir dosyada tutulması
- Gecikme süresinin iade tarihine göre otomatik hesaplanması
- Girdi doğrulamasının güçlendirilmesi ve birim testleri
