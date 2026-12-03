#pragma once
#include <stddef.h>
#include <string.h>
#include "LumaMatrix.h"

struct ReceptionRGB {
  uint8_t pixels[LARGEUR_MATRICE * HAUTEUR_MATRICE * 3];

  bool ajouter(const uint8_t *paquet, size_t taille) {
    if (taille < 4 || taille > 20 || paquet[0] != 0x22) {
      reinitialiser();
      return false;
    }

    const size_t debut = paquet[1] | (paquet[2] << 8);
    const size_t nombre = taille - 3;
    if (debut == 0) reinitialiser();
    if (debut != recus || nombre > sizeof(pixels) - recus) {
      reinitialiser();
      return false;
    }

    memcpy(pixels + recus, paquet + 3, nombre);
    recus += nombre;
    if (recus != sizeof(pixels)) return false;
    reinitialiser();
    return true;
  }

  void reinitialiser() { recus = 0; }

private:
  size_t recus = 0;
};
