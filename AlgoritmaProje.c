#include <stdio.h>

// define ile tablonun boyutlarının kaç olacağını belirleyecek sabitlerin
// adını PEYNIR ve AILE olarak bölerek gelecekte yapılabilecek güncellemelere
// hazır hale getirdik
#define PEYNIR 8
#define AILE 10

// Bir sonucun numarasını ve toplam puanını birlikte tutan yapı (struct)
typedef struct {
    int no;     // Ürün veya aile numarası (1'den başlar)
    int toplam; // O ürüne veya aileye ait toplam puan
} Sonuc;

int main() {
    char girisAdi[100];// Giriş dosyasını adını tutacak olan dizi
    char cikisAdi[100];//Çıkış dosyasının adını tutacak olan dizi
    int puanlar[PEYNIR][AILE];// 2D tablo oluşturmamızı sağlayan diziler
    FILE *giris, *cikis; // Gelecekte içini dolduracağamız adres tutan etiketler

    // 1. Kullanıcıdan dosya adlarını al
    printf("Puanlarin tutuldugu dosyanin adini giriniz : ");
    scanf("%99s", girisAdi);

    printf("Sonuclar hangi dosyaya kaydedilsin        : ");
    scanf("%99s", cikisAdi);

    // 2. Giriş dosyasını okuma modunda aç
    giris = fopen(girisAdi, "r");
    if (giris == NULL) {
        printf("Hata: %s dosyasi acilamadi!\n", girisAdi);
        return 1;
    }

    // 3. Dosyadan puanları 8x10 matrise oku
    for (int i = 0; i < PEYNIR; i++) {
        for (int j = 0; j < AILE; j++) {
            if (fscanf(giris, "%d", &puanlar[i][j]) != 1) {
                printf("Hata: Dosyadaki veri sayisi eksik veya hatali!\n");
                fclose(giris);
                return 1;
            }
        }
    }
    fclose(giris);

    // 4. En çok beğenilen ürünü (en yüksek satır toplamı) bul
    Sonuc enIyiUrun = {0, 0};
    for (int i = 0; i < PEYNIR; i++) {
        Sonuc urun = {i + 1, 0};
        for (int j = 0; j < AILE; j++) {
            urun.toplam += puanlar[i][j];
        }
        if (i == 0 || urun.toplam > enIyiUrun.toplam) {
            enIyiUrun = urun; // Numara ve toplam birlikte kopyalanır
        }
    }

    // 5. Ürünleri en az beğenen aileyi (en düşük sütun toplamı) bul
    Sonuc enKotuAile = {0, 0};
    for (int j = 0; j < AILE; j++) {
        Sonuc aile = {j + 1, 0};
        for (int i = 0; i < PEYNIR; i++) {
            aile.toplam += puanlar[i][j];
        }
        if (j == 0 || aile.toplam < enKotuAile.toplam) {
            enKotuAile = aile;
        }
    }

    // 6. Çıktı dosyasını yazma modunda aç ve sonucu kaydet
    cikis = fopen(cikisAdi, "w");
    if (cikis == NULL) {
        printf("Hata: %s dosyasi olusturulamadi!\n", cikisAdi);
        return 1;
    }

    fprintf(cikis, "En cok begenilen urun no: %d\n", enIyiUrun.no);
    fprintf(cikis, "En az begenen aile no: %d\n", enKotuAile.no);
    fclose(cikis);

    // 7. Ekrana bilgi mesajı yazdır
    printf("-----------------------------------------\n");
    printf("%s dosyasi basarili bir sekilde olusturuldu\n", cikisAdi);

    return 0;
}