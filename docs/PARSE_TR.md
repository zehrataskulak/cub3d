# cub3D parser ve execute entegrasyonu

Parser, subject v12.0 zorunlu bölümündeki sahne biçimini uygular. 2020
tarihli değerlendirme formu ayrıca çözünürlük (`R`), sprite dokusu (`S`),
haritada sprite ve `--save` ile BMP çıktısı istiyor. Bunlar v12.0 zorunlu
sahne biçimiyle çelişiyor. Intra'da kullanılacak formu doğrulayın. Eski
sürüm esas alınırsa dosya biçimi ve komut satırı sözleşmesi birlikte
değişmeli, ardından Zehra ilgili execute özelliklerini eklemeli.

## Çalıştırma

Linux'ta MiniLibX için libX11 ve libXext geliştirme paketleri gerekir.
Zehra'nın pencere ve arka plan çizimini örnek sahneyle başlatmak için
repo kökünde `make` ve `./cub3D map_exmpl.cub` çalıştır. `F` ve `C`
değerlerini değiştirince çizilen zemin ve tavan renkleri değişir. ESC
ve pencerenin kapatma düğmesi uygulamadan çıkar. `init_fake_data.c`,
harici sahne dosyasına geçilmeden önce kullanılan prototip verisidir.

Parser'ı ayrı doğrulamak için repo kökünde çalıştır:

```sh
make -C parse
./parse/parse_check tests/maps/basic.cub
make -C parse check
norminette parse tests/parse_check.c
```

Kontrol programı MLX başlatmadan parser'ı çalıştırır. Python 3 yalnızca
testler içindir. Texture yolları uygulamanın çalıştırıldığı dizine göre
çözülür. Parser'ın ayrı derleme hedefi `cc -Wall -Wextra -Werror` kullanır.

## Parser sözleşmesi

- `parse_scene(path, &data)` başarıda `0` döndürür ve `t_mapdata`yı
  doldurur. Hata durumunda `1` döndürür, stderr'e `Error\n` ve açıklama
  yazar, kendi ayırdığı kaynakları bırakır ve çıktı yapısını sıfırlar.
- Her sahne dosyasında `NO`, `SO`, `WE`, `EA`, `F` ve `C` birer
  defa bulunur. Sıraları serbest, harita en sondadır. RGB kanalları
  `0..255` aralığındadır ve renkler `0xRRGGBB` biçiminde paketlenir.
  Texture yolları için açma ve okuma kontrolü yapılır. Görüntü biçimi
  texture yükleme aşamasında ele alınır.
- Satır ve sütunlar sıfırdan başlar. `p_x` sütun + 0.5, `p_y` satır +
  0.5 ve `p_dir` başlangıç yönüdür. Haritada tam bir oyuncu gerekir.
- Harita satırları ayrı, NUL sonlandırmalı dizilerdir. `map_width` en
  uzun satırdır. Girinti, sondaki boşluklar, yalnızca boşluk içeren
  satırlar ve oyuncu harfi korunur. Tamamen boş bir satırdan sonra harita
  içeriği tekrar başlayamaz.
- Parser, her zemin ve oyuncu hücresinin dört komşusunu kontrol eder.
  Harita sınırı, kısa satırdaki eksik bir sütun veya boşluk açık kenar
  sayılır. Bu kontrol oyuncudan erişilemeyen bölgeleri de kapsar.
- Dört texture yolu ve bütün map satırları sahneye aittir. Kullanım
  bitince `parse_free_scene(&data)` çağrılır. Aynı yapıyı yeni bir
  sahneyle doldurmadan önce eski sahne serbest bırakılır.

`parse_scene.c` dosya ve harita aşamalarını bağlar. `parse_header.c`
içindeki bitler, her alanın görülüp görülmediğini kaydeder. Böylece
`0,0,0` geçerli bir renk olarak kalır. `parse_validate_map.c` önce
karakterleri ve oyuncuyu kontrol eder, sonra komşu satırların uzunluğunu
kullanarak yürünebilir hücrelerin dışarı açılmadığını doğrular.

## Zehra'nın execute kısmında yapacakları

`main` sahneyi pencere açmadan önce doğruluyor ve `init_player_angles`
ile oyuncunun başlangıç konumunu ve açısını kuruyor. Kök Makefile parser'ı
bağlayarak `cub3D` üretiyor. Pencere yeniden görünür olduğunda arka plan
görüntüsü tekrar çiziliyor. ESC, kapatma ve başlatma hatalarında sahne
ile oluşturulan pencere kaynakları serbest bırakılıyor.

1. Başlangıç açısından bakış vektörünü çıkar. X sağa ve Y aşağı artarken
   N `(0, -1)`, S `(0, 1)`, E `(1, 0)`, W `(-1, 0)` olur. Kamera
   düzlemini bakış vektörüne dik kur. Oyuncu hücresini zemin kabul et.
   Ray ve hareket erişimlerinde her satırın kendi uzunluğunu denetle
   ya da önce satırları boşlukla doldurarak dikdörtgen bir kopya oluştur.
2. Dört texture'ı sahnedeki yollardan yükle. Bozuk görüntüyü, yükleme hatasını
   ve geçersiz piksel verisini `Error\n` ve açıklama ile ele al.
   Texture boyutlarını ve satır uzunluklarını yüklenen görüntüden al.
3. Her ekran sütununda DDA ile ilk duvara kadar ilerle. Dik duvar
   mesafesinden sütun yüksekliğini, vurulan yüz ve konumdan texture
   seçimini ve koordinatını hesapla. Duvar sütunlarını mevcut MLX
   arka plan görüntüsünün üzerine çiz.
4. W/S ile ileri ve geri, A/D ile yana hareket, sol/sağ okla dönüş
   uygula. Tuş basma ve bırakmayı işle, açılış yönlerinin dördünü
   kontrol et, hareket ve dönüş sırasında görünümü akıcı güncelle.
5. Başarıyla yüklenen texture'ları mevcut temizleme yoluna ekle. Bir
   texture yarıda hata verirse önce yüklenenleri de serbest bırak.
6. Uçtan uca değerlendirmede eksik/fazla argüman ve bozuk `.cub` ile
   hatayı, geçerli düzensiz bir harita ile açılışı, texture yolları ve
   RGB değişince çizimin değişmesini test et. Dört başlangıç yönünü,
   kontrolleri, pencereyi küçültüp geri açmayı, ESC ve çarpıyı dene.
   Geçerli sahne, hatalı sahne ve yarım texture yüklemesini sızıntı
   kontrolüne dahil et.

Teslimden önce ortak kodun Norm kontrolünü ve İngilizce README'yi
tamamlayın. README'ye iki doğrulanmış 42 login'ini ve parser kodu, testler
ve entegrasyon notlarında AI desteği kullanıldığını ekleyin. Parser'ın
bellek sahipliğini ve komşu kontrolünü birlikte gözden geçirin.
