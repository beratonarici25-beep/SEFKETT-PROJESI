#include "raylib.h"
#include <math.h>
#include <stdio.h>

#define EKRAN_GENISLIK 1280
#define EKRAN_YUKSEKLIK 720
#define MAX_MERMI 50
#define MAX_DUSMAN 20

Texture2D arkaplan;
Texture2D kule;
Texture2D namlu;
Texture2D mermi_resmi;
Texture2D zombi1;
Texture2D iskelet;
Texture2D dev;
// coıns
int coin = 0;
// oldurulen dusman sayacları
int sayac_dev = 0;
int sayac_zombi = 0;
int sayac_iskelet = 0;
// kule canı
int kule_cani = 10;

// Zombi doğum aralığı icin degerler
float zombi_bekleme = 2.0f;
float zombi_sayac = 0;

typedef struct { // dusman VERİLERİ
    Vector2 konum;
    Vector2 hiz;
    int tip;
    int can;
    bool aktifmi;

} dusman;
dusman dusmanlar[MAX_DUSMAN];

typedef struct { // MERMİNİN VERİLERİ
    Vector2 konum;
    Vector2 hiz;
    bool mermi_aktifmi;
} Mermi;

Mermi mermiler[MAX_MERMI];
// ATIŞ BEKLEME DEĞERLERİ
float atis_bekleme = 0.5f;
float atis_sayac = 0;

void Guncelle(void) {
    if (kule_cani <= 0) {
        return;
    }
    atis_sayac -= GetFrameTime();
    zombi_sayac -= GetFrameTime();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && atis_sayac <= 0) {
        for (int i = 0; i < MAX_MERMI; i++) { // MERMİLERİ GEZ
            if (!mermiler[i].mermi_aktifmi) { // MERMİNİN YERİ BOŞMU
                mermiler[i].mermi_aktifmi = 1;
                mermiler[i].konum = (Vector2){136, 296};
                Vector2 fare = GetMousePosition();
                float yatay_fark = fare.x - 136;
                float dikey_fark = fare.y - 296;
                float aci = atan2f(dikey_fark, yatay_fark);
                mermiler[i].hiz.x = cosf(aci) * 800;
                mermiler[i].hiz.y = sinf(aci) * 800;
                atis_sayac = atis_bekleme; // ATIŞ BEKLEME

                break;
            }
        }
    }
    for (int j = 0; j < MAX_MERMI; j++) {                              // MERMLERİ GEZ
        if (mermiler[j].mermi_aktifmi) {                               // MERMİ ATIŞ İCİN AKTİFMİ
            mermiler[j].konum.x += mermiler[j].hiz.x * GetFrameTime(); // MERMİ X KONUMU DEĞİŞTİR
            mermiler[j].konum.y += mermiler[j].hiz.y * GetFrameTime(); // MERMİ Y KONUMU DEĞİŞTİR
            if (mermiler[j].konum.x > EKRAN_GENISLIK || mermiler[j].konum.x < 0 ||
                mermiler[j].konum.y > EKRAN_YUKSEKLIK ||
                mermiler[j].konum.y < 0) { // MERMİ EKRANDAN CIKINCA AKTİF OLMAMASSINI SAĞLAR
                mermiler[j].mermi_aktifmi = 0;
            }
        }
    }
    if (zombi_sayac <= 0) // zombılerın bellı aralıklarla dogması ıcın
    {
        for (int i = 0; i < MAX_DUSMAN; i++) // Dusmanları gezıyor
        {
            if (!dusmanlar[i].aktifmi) {
                dusmanlar[i].aktifmi = 1;
                dusmanlar[i].konum = (Vector2){EKRAN_GENISLIK, 488};
                dusmanlar[i].hiz = (Vector2){-60, 0};
                dusmanlar[i].tip =
                    GetRandomValue(0, 2); // 0 1 2 arasında random sayı verır ve bu tip ı atar
                if (dusmanlar[i].tip == 2) {
                    dusmanlar[i].konum.y = 424;
                }
                if (dusmanlar[i].tip == 0) // zombının canı
                {
                    dusmanlar[i].can = 2;
                }
                if (dusmanlar[i].tip == 1) // iskletın canı
                {
                    dusmanlar[i].can = 1;
                }
                if (dusmanlar[i].tip == 2) // devın canı
                {
                    dusmanlar[i].can = 4;
                }

                zombi_sayac = zombi_bekleme;

                break;
            }
        }
    }
    for (int j = 0; j < MAX_DUSMAN; j++) {
        if (dusmanlar[j].aktifmi) {
            dusmanlar[j].konum.x +=
                dusmanlar[j].hiz.x * GetFrameTime(); // dusmanların konumunu hıza gore guncelleme
            if (dusmanlar[j].konum.x <= 210) {
                if (dusmanlar[j].tip == 0) {
                    kule_cani = kule_cani - 2;
                }
                if (dusmanlar[j].tip == 1) {
                    kule_cani--;
                }
                if (dusmanlar[j].tip == 2) {
                    kule_cani -= 4;
                }
                dusmanlar[j].aktifmi = 0;
            }
        }
    }
    // mermemı ve dusman kutusunun carpısmasının kontrolu
    for (int j = 0; j < MAX_MERMI; j++) {
        for (int k = 0; k < MAX_DUSMAN; k++) {
            if (mermiler[j].mermi_aktifmi && dusmanlar[k].aktifmi) {

                Rectangle kutu = {dusmanlar[k].konum.x, dusmanlar[k].konum.y, 96, 128};

                if (dusmanlar[k].tip == 2) { // dev ıcın kutunun degısmesını saglar
                    kutu.width = 160;
                    kutu.height = 192;
                }
                if (CheckCollisionPointRec(mermiler[j].konum,
                                           kutu)) { // mermi ve kutu cakısıyormu kontrolu
                    mermiler[j].mermi_aktifmi = 0;  // mermı carpınca aktıflıgı gıder ve sılınır
                    dusmanlar[k].can--;             // dusmanın canı azalır
                    if (dusmanlar[k].can <= 0)      // dusmanın canının bıtmesını kontrol eder
                    {
                        if (dusmanlar[k].tip ==
                            0) { // olen zombının verecegı coın ve toplam oldurme sayımız
                            sayac_zombi++;
                            coin += 5;
                        }
                        if (dusmanlar[k].tip ==
                            1) { // olen iskeletin verecegı coın ve toplam oldurme sayımız
                            sayac_iskelet++;
                            coin += 3;
                        }
                        if (dusmanlar[k].tip ==
                            2) { // olen devin verecegı coın ve toplam oldurme sayımız
                            sayac_dev++;
                            coin += 10;
                        }
                        dusmanlar[k].aktifmi = 0; // canı bıtınce dusmanın aktıflıgı gıder ve
                    }
                }
            }
        }
    }
}

void ciz(void) {
    BeginDrawing();
    DrawTexture(arkaplan, 0, 0, WHITE);
    DrawTexture(kule, 40, 264, WHITE);
    Rectangle kaynak = {0, 0, 128, 48};    // NAMLU İCİN ACILAN BOS KUTU
    Rectangle hedef = {136, 296, 128, 48}; // NAMLU İCİN ACILAN KUTUNUN NEREDE DURACAGI
    Vector2 merkez = {24, 24};             // NAMLUNUN DONMESI ICIN SECILEN MERKEZ
    Vector2 fare = GetMousePosition();
    float yatay_fark = fare.x - 136;
    float dikey_fark = fare.y - 296;
    float aci = atan2f(dikey_fark, yatay_fark) * RAD2DEG; // MOUSE GORE NAMLUNUN ACISI
    DrawTexturePro(namlu, kaynak, hedef, merkez, aci, WHITE);

    for (int d = 0; d < MAX_MERMI; d++) { // MERMİ CİZİM
        if ((mermiler[d].mermi_aktifmi)) {
            Vector2 m_mermi = {20, 8};
            Rectangle k_mermi = {0, 0, 40, 16};
            Rectangle h_mermi = {mermiler[d].konum.x, mermiler[d].konum.y, 40, 16};
            float mermi_aci = atan2f(mermiler[d].hiz.y, mermiler[d].hiz.x) * RAD2DEG;
            DrawTexturePro(mermi_resmi, k_mermi, h_mermi, m_mermi, mermi_aci, WHITE);
        }
    }
    for (int i = 0; i < MAX_DUSMAN; i++) {
        if (dusmanlar[i].aktifmi) {
            if (dusmanlar[i].tip == 0) // tip 0 ise zombi cizdir
            {
                DrawTextureV(zombi1, dusmanlar[i].konum, WHITE);
            }
            if (dusmanlar[i].tip == 1) // tip 1 ise iskelet cizdir
            {
                DrawTextureV(iskelet, dusmanlar[i].konum, WHITE);
            }
            if (dusmanlar[i].tip == 2) // tip 2 ise dev cizdir
            {

                DrawTextureV(dev, dusmanlar[i].konum, WHITE);
            }
        }
    }
    DrawText(TextFormat("Can: %d", kule_cani), 20, 20, 30, WHITE);
    DrawText(TextFormat("Coin: %d", coin), 20, 50, 30, YELLOW);
    if (kule_cani <= 0) {
        DrawRectangle(0, 0, EKRAN_GENISLIK, EKRAN_YUKSEKLIK, Fade(BLACK, 0.7f));
        DrawText(TextFormat("OYUN BITTI"), 350, 200, 60, RED);
        DrawText(TextFormat("Toplam Coin : %d", coin), 400, 250, 50, YELLOW);
        DrawText(TextFormat("Oldurugun Yaratiklar"), 400, 300, 60, GREEN);
        DrawText(TextFormat("Zombi: %d", sayac_zombi), 350, 350, 50, WHITE);
        DrawText(TextFormat("Iskelet: %d", sayac_iskelet), 350, 400, 50, WHITE);
        DrawText(TextFormat("Dev: %d", sayac_dev), 350, 450, 50, WHITE);
    }

    EndDrawing();
}

int main() {

    InitWindow(EKRAN_GENISLIK, EKRAN_YUKSEKLIK, "Kule Savunma");
    arkaplan = LoadTexture("resimler/arkaplan.png");
    kule = LoadTexture("resimler/kule.png");
    namlu = LoadTexture("resimler/kule_namlu.png");
    mermi_resmi = LoadTexture("resimler/mermi.png");
    zombi1 = LoadTexture("resimler/zombi_1.png");
    iskelet = LoadTexture("resimler/iskelet_1.png");
    dev = LoadTexture("resimler/dev_1.png");

    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        Guncelle();
        ciz();
    }

    return 0;
}
