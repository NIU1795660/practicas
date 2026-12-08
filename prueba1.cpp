#include <iostream>
#include <vector>
#include <cassert>

// Parte 1: Genera todos los subconjuntos de 'nums'
void generarSubconjuntos(const std::vector<int>& nums, int indice, std::vector<int>& actual, std::vector<std::vector<int>>& resultado) {
    // TODO: Caso base
    if (indice == nums.size()){
        resultado.push_back(actual);
        return;
    }
    // TODO: Decisión 1 -> Incluir nums[indice], explorar, y deshacer (pop_back)
    actual.push_back(nums[indice]);
    generarSubconjuntos(nums, indice + 1, actual, resultado);
    // TODO: Decisión 2 -> No incluir nums[indice] y explorar
    actual.pop_back();
    generarSubconjuntos(nums, indice + 1, actual, resultado);
}

// Parte 2: Encuentra subconjuntos que sumen exactamente 'objetivo' (con poda)
void subconjuntosSumaK(const std::vector<int>& nums, int indice, int sumaActual, int objetivo, std::vector<int>& actual, std::vector<std::vector<int>>& resultado) {
    // TODO: Poda (si sumaActual > objetivo, cortar aquí)
    if (sumaActual > objetivo) return;
    // TODO: Caso base (si sumaActual == objetivo, guardar y retornar)
    // Ojo: recuerda comprobar si indice == nums.size()
    if (sumaActual == objetivo) {
        resultado.push_back(actual);
        return;
    }
    if (indice == nums.size()) return;
    // TODO: Decisión 1 -> Incluir nums[indice]
    actual.push_back(nums[indice]);
    subconjuntosSumaK(nums, indice + 1, sumaActual + nums[indice], objetivo, actual, resultado);
    actual.pop_back();
    // TODO: Decisión 2 -> No incluir nums[indice]
    subconjuntosSumaK(nums, indice + 1, sumaActual, objetivo, actual, resultado);
}

int main() {
    std::vector<int> nums = {2, 3, 5, 7};

    // --- Prueba Parte 1 ---
    std::vector<int> actual;
    std::vector<std::vector<int>> todos;
    generarSubconjuntos(nums, 0, actual, todos);

    assert(todos.size() == 16); // 2^4 = 16 subconjuntos
    std::cout << "Parte 1 OK: " << todos.size() << " subconjuntos generados.\n";

    // --- Prueba Parte 2 ---
    std::vector<std::vector<int>> suman10;
    actual.clear();
    subconjuntosSumaK(nums, 0, 0, 10, actual, suman10);

    // Deberían salir 2 combinaciones: {2, 3, 5} y {3, 7}
    assert(suman10.size() == 2);
    std::cout << "Parte 2 OK: Combinaciones que suman 10:\n";
    for (const auto& sub : suman10) {
        std::cout << "{ ";
        for (int x : sub) std::cout << x << " ";
        std::cout << "}\n";
    }

    return 0;
}