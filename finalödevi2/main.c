#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 1. Veri Yapýsý Tanýmý
struct Ogrenci {
    int id;
    char ad[50];
    struct Ogrenci *next; // Bir sonraki düðümün adresini tutan gösterici
};

// 2. Yeni Kayýt Ekleme Fonksiyonu (Listenin Baþýna Ekleme)
void basaEkle(struct Ogrenci **head, int id, char ad[]) {
    // Bellekten yeni bir düðüm alaný ayýr
    struct Ogrenci *yeniNode = (struct Ogrenci*)malloc(sizeof(struct Ogrenci));
    
    if (yeniNode == NULL) {
        printf("Bellek hatasi!\n");
        return;
    }

    // Verileri düðümün içine yerleþtir
    yeniNode->id = id;
    strcpy(yeniNode->ad, ad);

    // Yeni düðümü mevcut listenin baþýna baðla
    yeniNode->next = *head;
    
    // Listenin baþlangýç noktasýný bu yeni düðüm yap
    *head = yeniNode;
    
    printf("Kayit eklendi: %s\n", ad);
}

// 3. Listeyi Ekrana Yazdýrma Fonksiyonu
void listele(struct Ogrenci *head) {
    struct Ogrenci *gecici = head;

    if (gecici == NULL) {
        printf("Liste su an bos.\n");
        return;
    }

    printf("\n--- Guncel Ogrenci Listesi ---\n");
    while (gecici != NULL) {
        printf("[ID: %d | Isim: %s] -> ", gecici->id, gecici->ad);
        gecici = gecici->next; // Bir sonraki düðüme geç
    }
    printf("NULL (Listenin Sonu)\n");
}

// 4. Ana Program
int main() {
    struct Ogrenci *listeBaslangici = NULL; // Baþlangýçta liste boþ

    // Manuel olarak veri ekleyelim
    basaEkle(&listeBaslangici, 10, "Ali");
    basaEkle(&listeBaslangici, 20, "Veli");
    basaEkle(&listeBaslangici, 30, "Ayse");

    // Listeyi göster
    listele(listeBaslangici);

    // 5. Bellek Temizliði (Önemli!)
    struct Ogrenci *silinecek;
    while (listeBaslangici != NULL) {
        silinecek = listeBaslangici;
        listeBaslangici = listeBaslangici->next;
        free(silinecek); // Belleði iade et
    }

    printf("\nBellek temizlendi, program kapatiliyor.\n");
    return 0;
}
