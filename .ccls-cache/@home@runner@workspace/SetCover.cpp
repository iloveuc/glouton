#include <cstdlib>
#include <iostream>
#include <fstream>
#include <string>
#include "SetCover.h"
using namespace std;

coord* maisonsAleatoires(int n, int l, int h){
  coord* maisons = new coord[n];
	int maxl = l-11;
	int maxh = h-11;
  for(int i = 0; i < n; i++){
		maisons[i].x = rand()%(maxh-10 + 1) + 10;
		maisons[i].y = rand()%(maxl-10 + 1) + 10;
	}
  return maisons;
}

bool couvre(int i, int j, coord* maisons, int dcouv){
	int xi = maisons[i].x;
	int xj = maisons[j].x;
	int yi = maisons[i].y;
	int yj = maisons[j].y;
	int dist = ((xi-xj)*(xi-xj))+((yi-yj)*(yi-yj));
  return dist <= (dcouv * dcouv);
}

bool** graphe(int n, coord* maisons, int dcouv){
  bool** G = new bool*[n];
  for (int i=0; i < n; i++) G[i] = new bool[n];
	for(int i = 0; i < n-1; i++){
		for(int j = 1; j < n; j++){
			if(i == j){
				G[i][j] = false;
			}
			if(couvre(i,j,maisons,dcouv) && i != j){
				G[i][j] = true;
				G[j][i] = true;
			}
			else{
				G[i][j] = false;
				G[j][i] = false;
			}
		}
	}
	G[0][0] = false; 
  return G;
}

int prochaineMaison(int n, bool** G, bool* couvertes){
	int compteur[n];
	for(int i = 0; i < n; i++){
		compteur[i] = 0;
	}
	for(int i = 0; i < n; i++){
		if(!couvertes[i]){
			for(int j = 0; j < n; j++){
				if(G[i][j]){
					compteur[i] += 1;
				}
			}
		}
	}
	int max = -1;
	int indiceMax = -1;
	for(int i = 0; i < n; i++){
    if (compteur[i] > max){
      max = compteur[i];
			indiceMax = i;
		}
	}
	if(max != 0){
		for(int j = 0; j < n; j++){
			if(G[indiceMax][j]){
				couvertes[j] = true;
			}
		}
		couvertes[indiceMax] = true;
		return indiceMax;
	}
	else{
		for(int i = 0; i < n; i++){
			if(!couvertes[i]){
				couvertes[i] = true;
				return i;
			}
		}
	}
	return n;
}

int placementGlouton(int n, bool** G, bool* emetteurs){
  int nb = 0;
	bool couvert[n];
	for(int i = 0; i < n; i++){
		couvert[i] = false;
	}
	for(int i = 0; i < n; i++){
		emetteurs[i] = false;
	}
	int i = -1;
	while(i < n){
		i = prochaineMaison(n, G, couvert);
		if(i != n){
			emetteurs[i] = true;
			nb++;
		}
	}
	return nb;
}

//fonction pour savoir si tout les emetteurs recouvrent toutes les villes
bool estCouvert(int n, bool** G, bool* emetteurs){
	bool couv[n];
	for(int i = 0; i < n; i++){
		couv[i] = false;
	}
	for(int i = 0; i < n; i++){
		if(emetteurs[i] == true){
			couv[i] = true;
			for(int j = 0; j < n; j++){
				if(G[i][j]){
					couv[j] = true;
				}
			}
		}
	}
	for(int i = 0; i < n; i++){
		if(couv[i] == false){
			return false;
		}
	}
	return true;
}

//copie du tableau booléen en paramètre
bool* copieTableau(int n, bool* tableau){
	bool* copie;
	for(int i = 0; i < n; i++){
		copie[i] = tableau[i];
	}
	return copie;
}

//optention du tableau emetteurs
bool* tableauBinaire(int nombre, int n, bool* binaire){
	for(int i = 0; i < n; i++){
		if((nombre % 2) == 1){
			binaire[i] = true;
		}
		else{
			binaire[i] = false;
		}
		nombre /= 2;
	}
	return binaire;
}

//nombre d'emetteurs
int nbEmetteurs(int n, bool* emetteurs){
	int nb = 0;
	for(int i = 0; i < n; i++){
		if(emetteurs[i] == true){
			nb++;
		}
	}
	return nb;
}

//obtenir le nombre d'itérations
int iterations(int nb, int n){
	int resultat = 1;
	for(int i = 0; i < n; i++){
		resultat *= nb;
	}
	return resultat-1;
}

int placementOptimal(int n, bool** G, bool* emetteurs){
	int max = n;
	for(int i = 0; i < n; i++){
		emetteurs[i] = false;
	}
	bool* emetteurs2 = copieTableau(n, emetteurs);
	max = placementGlouton(n, G, emetteurs);
	int iter = iterations(2,n);
	for(int i = 1; i <= iter; i++){ //on commence à un car 0 n'est jamais solutions, on ne peut rien couvrir avec 0 emetteurs
		cout << "iteration " << i << " sur " << iter << endl;
		emetteurs2 = tableauBinaire(i, n, emetteurs2);
		int nbMax = nbEmetteurs(n, emetteurs2);
		if(nbMax < max){
			if(estCouvert(n, G, emetteurs2)){
				max = nbMax;
				emetteurs = tableauBinaire(i, n, emetteurs);
			}
		}
	}
	return max;
}
