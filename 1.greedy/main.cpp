#include <iostream>
#include <random>
#include <set>
#include <vector>

class graph {
private:
  const int nv;
  std::vector<int> g;

public:
  graph(int n) : nv(n) { g.resize(n * (n - 1) / 2, 0); }
  int &edge(int i, int j) {
    if (j >= i)
      return g[i * (i - 1) / 2 + j];
    else
      return g[j * (j - 1) / 2 + i];
  }
};

void greedyc(graph &G, std::set<int> &no_col, std::set<int> &nuevo_color,
             std::vector<int> &tabla_color, int color) {
  // no_col es el conjunto de vértices de G que no han sido coloreados
  // nuevo_color es el conjunto de vértices de G a los cuales se les asignará el
  // nuevo color vertices son de 0 a n-1, donde n es el número de vértices de G
  // tabla_color es un vector de tamaño n, donde tabla_colores[i] es el color
  // asignado al vértice i
  // color es el nuevo color que se va a asignar a los
  // vértices de nuevo_color
  //
  // asigna a "nuevo_color" el conjunto de vértices
  // de G a los cuales puede darse el mismo nuevo color
  // sin entrar en conflicto con los ya coloreados
  //
  nuevo_color.clear();
  for (const auto &q : no_col) {
    bool adyacente = false;
    for (const auto &w : nuevo_color) {
      if (G.edge(q, w) == 1) {
        adyacente = true;
        break;
      }
    }
    if (!adyacente) {
      tabla_color[q] = color;
      nuevo_color.insert(q);
    }
  }
}

void greedy(graph &G, int nv, std::vector<int> &tabla_color) {
  // tabla_color es un vector de tamaño n, donde tabla_colores[i] es el color
  // asignado al vértice i
  //
  // asigna a cada vértice de G un color diferente al de sus adyacentes
  //
  int color = 0;
  std::set<int> nuevo_color, no_col;
  for (int i = 0; i < nv; ++i) {
    no_col.insert(i);
  }
  while (true) {
    greedyc(G, no_col, nuevo_color, tabla_color, color);
    for (const auto &q : nuevo_color) {
      no_col.erase(q);
    }
    if (no_col.empty()) {
      return;
    }
    color++;
  }
}

void greedy_optimo(graph &G, int nv, std::vector<int> &tabla_color) {
  // Inicializamos todos los nodos sin color (-1)
  tabla_color.assign(nv, -1);

  // Array temporal para marcar qué colores están usados por los vecinos
  // prohibido[c] = true significa que un vecino ya tiene el color c
  std::vector<bool> prohibido(nv, false);

  // El primer nodo siempre recibe el color 0
  tabla_color[0] = 0;

  for (int u = 1; u < nv; u++) {
    // 1. Marcar colores de los vecinos como "prohibidos"
    for (int v = 0; v < nv; v++) {
      if (u != v && G.edge(u, v) == 1 && tabla_color[v] != -1) {
        prohibido[tabla_color[v]] = true;
      }
    }

    // 2. Buscar el primer color disponible (el más bajo)
    int color;
    for (color = 0; color < nv; color++) {
      if (!prohibido[color])
        break;
    }

    // 3. Asignar el color encontrado
    tabla_color[u] = color;

    // 4. Limpiar el array de prohibidos para el siguiente nodo (O(grado de u))
    for (int v = 0; v < nv; v++) {
      if (u != v && G.edge(u, v) == 1 && tabla_color[v] != -1) {
        prohibido[tabla_color[v]] = false;
      }
    }
  }
}

// con matriz de adyacencia es O(n^2) y con lista de adyacencia es O(n + m)
// donde m es el número de aristas
void greedy_lista(std::vector<std::vector<int>> &adj, int nv,
                  std::vector<int> &tabla_color) {
  tabla_color.assign(nv, -1);
  std::vector<bool> prohibido(nv, false);

  tabla_color[0] = 0; // Primer nodo color 0

  for (int u = 1; u < nv; u++) {
    // 1. Mirar SOLO a los vecinos reales
    for (int v : adj[u]) {
      if (tabla_color[v] != -1) {
        prohibido[tabla_color[v]] = true;
      }
    }

    // 2. Buscar primer color libre
    int color;
    for (color = 0; color < nv; color++) {
      if (!prohibido[color])
        break;
    }

    tabla_color[u] = color;

    // 3. Limpiar solo lo que usamos (muy rápido)
    for (int v : adj[u]) {
      if (tabla_color[v] != -1) {
        prohibido[tabla_color[v]] = false;
      }
    }
  }
}

int main() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<> dis(0, 1);
  const int n = 4; // Número de vértices
  graph G(n);
  // std::cout << "   1 2 3 " << std::endl;
  for (int i = 0; i < n; ++i) {
    // std::cout << i << ": ";
    for (int j = i + 1; j < n; ++j) {
      int r = dis(gen);
      G.edge(i, j) = r;
      std::cout << "(" << i << "," << j << ")" << "=" << r << " ";
    }
    std::cout << std::endl;
  }
  std::vector<int> tabla_color(n, -1);
  std::vector<int> tabla_color2(n, -1);
  greedy(G, n, tabla_color);
  for (int c : tabla_color) {
    std::cout << c << " ";
  }
  std::cout << std::endl; // Salto de línea al final
  greedy_optimo(G, n, tabla_color2);
  for (int c : tabla_color2) {
    std::cout << c << " ";
  }
  std::cout << std::endl; // Salto de línea al final
  return 0;
}
