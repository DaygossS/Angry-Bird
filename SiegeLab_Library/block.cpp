#include "pch.h"

// =========================================================================
// INDICES — block.cpp : dessiner une boîte qui a tourné
// =========================================================================
//
// DrawCube de raylib dessine une boîte DROITE. Or un bloc qui tombe
// tourne. L'énoncé demande d'utiliser rlgl (#include "rlgl.h") :
//   1. rlPushMatrix();          : « je vais modifier le repère »
//   2. rlMultMatrixf(matrice);  : applique position + rotation du corps.
//      La matrice vient de Cyclone : body.getGLTransform(float[16]) te
//      remplit un tableau de 16 floats au bon format pour OpenGL.
//   3. DrawCube(à l'origine {0,0,0}, largeur, hauteur, profondeur, couleur)
//      : comme le repère est déjà déplacé et tourné, on dessine au centre.
//   4. rlPopMatrix();           : « je remets le repère comme avant »
//   Astuce : DrawCubeWires en plus pour voir les arêtes.
//
// Ce dessin est le même pour TOUS les blocs -> il va ici, dans Block, et
// les filles n'ont qu'à donner leurs dimensions et leur couleur.
// =========================================================================
