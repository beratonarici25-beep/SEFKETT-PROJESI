#include "raylib.h"
#include <math.h>
#include <stdio.h>

#define EKRAN_GENISLIK 1280
#define EKRAN_YUKSEKLIK 720
#define MAX_MERMI 50

Texture2D arkaplan;
Texture2D kule;
Texture2D namlu;
Texture2D mermi_resmi;
// MERMİNİN VERİLERİ
typedef struct {
    Vector2 konum;
    Vector2 hiz;
    bool mermi_aktifmi;
} Mermi;

Mermi mermiler[MAX_MERMI];
// ATIŞ BEKLEME DEĞERLERİ
float atis_bekleme = 0.5f;
float atis_sayac = 0;

void Guncelle(void) {
    atis_sayac -= GetFrameTime();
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

    EndDrawing();
}

int main() {

    InitWindow(EKRAN_GENISLIK, EKRAN_YUKSEKLIK, "Kule Savunma");
    arkaplan = LoadTexture("resimler/arkaplan.png");
    kule = LoadTexture("resimler/kule.png");
    namlu = LoadTexture("resimler/kule_namlu.png");
    mermi_resmi = LoadTexture("resimler/mermi.png");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        Guncelle();
        ciz();
    }

    return 0;
}
