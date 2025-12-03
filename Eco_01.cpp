#include <iostream>
#include <vector>
#include <random>
#include <unordered_map>
#include <unordered_set>
#include <thread>
#include <chrono>
#include <cstdlib>


using namespace std;

void imprimir(const vector<int>& vec) {
    for(int f : vec) 
        cout << f << " ";
    cout << endl;
}

void imprimirMatriz(const vector<vector<int>>& mat) {
    for (const auto& fila : mat) {
        for (int celda : fila) {
            if (celda == 1) cout << "■ ";  // viva
            else cout << "  ";              // muerta
        }
        cout << endl;
    }
}

bool EsPar(int x){
  bool par;
  if (x % 2 == 0){
     par = true;
  }
  else{
    par = false;
  }

  return par;
}

int randomizer(){
  int x;
  random_device rd;
  mt19937 gen(rd());
  uniform_int_distribution<> dist(0,9);
  x = dist(gen);
  return x; 
}

vector<pair<int,int>> direcciones = {
    {-1, -1}, {-1, 0}, {-1, 1},
    { 0, -1},          { 0, 1},
    { 1, -1}, { 1, 0}, { 1, 1}
};

//Acabo de meter los unordered maps, ahora lo que hay que intentar hacer es meter todas las cordenadas vivas y aplicar la logica del juego. Dejo aqui el enlace por si acaso https://es.wikipedia.org/wiki/Juego_de_la_vida


struct pair_hash {
    size_t operator()(const pair<int,int>& p) const {
        return hash<int>()(p.first) ^ (hash<int>()(p.second) << 1);
    }
};

int contarVecinos(const vector<vector<int>>& map, int x, int y){
  int filas = map.size();
  int columnas = map[0].size();

  int vecinosvivos = 0;

  for (auto d : direcciones){
    int nx = x + d.first;
    int ny = y + d.second;
    
    if (nx >= 0 && nx < filas && ny >= 0 && ny < columnas){
      if (map[nx][ny] == 1){
        vecinosvivos++;
      }
    }
  

  }
  
  return vecinosvivos;

}

template <typename T>
void imprimirCord(const T& contenedor) {
    for (const auto& p : contenedor)
        cout << "(" << p.first << "," << p.second << ") ";
    cout << endl;
}


int main (){
  
  srand(time(NULL));


  //int Semilla = randomizer();
  int Xran = randomizer();
  int Yran = randomizer();

  int aleatorio = randomizer();

  cout << aleatorio << endl;

  int filas = 30;
  int columnas = 30;
  vector<vector<int>> map(filas, vector<int>(columnas, 0));

  
 /* if(EsPar(Semilla)){
    map[Xran][Yran] = 1;
  }
  else{
    map[Xran][Yran] = 2;
  }
*/

  map[Xran][Yran] = 1;
  imprimirMatriz(map);
  
  bool par = EsPar(aleatorio);

  if (par){
    cout << "El número es par" << endl;
  }
  else {
    cout << "El número no es par" << endl;

  }

  vector<vector<int>> cord_vivas;

  unordered_set<pair<int, int>, pair_hash> vivasRepetidas;

  /*
  for (int i = 0; i < 10; i++){

    Xran = randomizer();
    Yran = randomizer();
    
    if (vivasRepetidas.count({Xran, Yran})){
      Xran = randomizer();
      Yran = randomizer(); 
    }
    cord_vivas.push_back({Xran,Yran});
    map[Xran][Yran] = 1;
    vivasRepetidas.insert({Xran,Yran});

  }*/
  /*  
  int num_vivas = filas * columnas / 20; // ~5% del grid
  for (int k = 0; k < num_vivas; k++) {
    int x = rand() % filas;
    int y = rand() % columnas;
    map[x][y] = 1;
  }

  */
  // Genera varias "colonias" de células en diferentes zonas
int num_colonias = 5 + rand() % 5; // 5-9 colonias

for (int c = 0; c < num_colonias; c++) {
    // Centro de la colonia
    int centro_x = 5 + rand() % (filas - 10);
    int centro_y = 5 + rand() % (columnas - 10);
    
    // Tamaño de la colonia (entre 3-8 células)
    int tamaño = 3 + rand() % 6;
    
    for (int k = 0; k < tamaño; k++) {
        // Células cerca del centro (radio de 2-3)
        int offset_x = (rand() % 5) - 2; // -2 a +2
        int offset_y = (rand() % 5) - 2;
        
        int x = centro_x + offset_x;
        int y = centro_y + offset_y;
        
        if (x >= 0 && x < filas && y >= 0 && y < columnas) {
            map[x][y] = 1;
        }
    }
}
  imprimirMatriz(cord_vivas);
  /* 
  imprimir(cord_vivas[0]);

  imprimirMatriz(map);
  */
  int vecinos = contarVecinos(map, 3, 9);
  
  cout << vecinos << endl;
  
  imprimirCord(vivasRepetidas);
  while (true){
    system("clear");
    imprimirMatriz(map);

    this_thread::sleep_for(chrono::milliseconds(300));

    vector<vector<int>> nuevoMap = map;
    for (int i = 0; i < filas; i++){
      for (int j = 0; j < columnas; j++){
        int vecinos2 = contarVecinos(map, i, j);
      
        if (map[i][j] == 1){
            if (vecinos2 != 2 && vecinos2 != 3){
              nuevoMap[i][j] = 0;
            }
          }
        else {
          if (vecinos2 == 3){
            nuevoMap[i][j] = 1;
          }
        }

      }
  }
  
  map = nuevoMap;
  

  imprimirMatriz(map);
  cout << endl;
  }
}
