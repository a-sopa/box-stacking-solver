#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

struct Block {
    int w;
    int l;
    int h;
};

struct OrientedBlock {
    int w, l, h;
    int original_id;
};

void parseInputData(vector<Block>& blocks) {
    int N;
    cin >> N;

    blocks.resize(N);

    for (int i = 0; i < N; i++) {
        cin >> blocks[i].w
            >> blocks[i].l
            >> blocks[i].h;
    }
}

bool compareOrientations(const OrientedBlock& a, const OrientedBlock& b) {
    if (a.w != b.w){ //Maior largura primeiro
        return a.w > b.w;
    }
    if (a.l != b.l){ //Se empatar, maior comprimento primeiro
        return a.l > b.l;
    }

    return a.h > b.h; //Se empatar tudo, maior altura primeiro
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    vector<Block> blocks;

    parseInputData(blocks);

    vector<OrientedBlock> orientations;

    int size = blocks.size();
    orientations.reserve(size * 3);

    for (int i = 0; i < size; i++) {
        int a = blocks[i].w;
        int b = blocks[i].l;
        int c = blocks[i].h;

        int d[3] = {a, b, c};
        std::sort(d, d+3);

        // As orientações possíveis baseadas nas permutações das dimensões
        // Orientação 1: a maior dimensão fica na vertical.
        // Base = d[0] x d[1], altura = d[2]
        orientations.push_back({d[0], d[1], d[2], i});

        // Orientação 2: a dimensão do meio fica na vertical.
        // Base = d[0] x d[2], altura = d[1]
        if (d[1] != d[2]){ 
            orientations.push_back({d[0], d[2], d[1], i});
        }

        // Orientação 3: a menor dimensão fica na vertical.
        // Base = d[0] x d[1], altura = d[2]
        if (d[0] != d[1]){
            orientations.push_back({d[1], d[2], d[0], i});
        }
    }

    std::sort(orientations.begin(), orientations.end(), compareOrientations);

    int n_orient = orientations.size();
    
    //Utilizar o l como indice da arvore de Fenwick

    vector<int> list_l(n_orient); //Criar um vetor com todos os l's
    for (int i = 0; i < n_orient; i++){
        list_l[i] = orientations[i].l;
    }
    
    std::sort(list_l.begin(), list_l.end()); //Ordenar por ordem crescente
    list_l.erase(unique(list_l.begin(), list_l.end()), list_l.end()); //Apagar repetidos

    int k = list_l.size(); //Numero de l's distintos

    vector<int> pos(n_orient); //pos[i] = posição (1...k) de l da orientacao i na árvore 
    for (int i = 0; i < n_orient; i++){
        // lower_bound devolve o índice de l em list_l (0..K-1); K - índice dá 1..K invertido
        pos[i] = k - (lower_bound(list_l.begin(), list_l.end(), orientations[i].l) - list_l.begin());
    }

    vector<pair<int, int>> bit(k+1, make_pair(0, -1));
    
    vector<int> h_max(n_orient); //h_max[i] = altura máxima de uma torre com i no topo
    vector<int> parent(n_orient, -1); //parent[i] = orientacao imediatamente abaixo de i

    int max_height = 0; //Melhor altura encontrada
    int best_index = 0; //Indice dessa altura

    int start = 0;
    int end = 0;
    //Calcula o h_max de cada grupo (altura) antes de colocar na arvore 
    while(start < n_orient){
        //Encontra o fim do grupo [s,e[
        end = start;
        while (end < n_orient && orientations[end].w == orientations[start].w){
            end++;
        }

        //Calcula o dp do grupo todo antes de o inserir na árvore
        for (int i = start; i < end; i++){
            pair<int, int> best = make_pair(0, -1); //Melhor par encontrado (começa vazio)

            //Percorre de 1..pos[i]-1 da árvore
            for (int p = pos[i] - 1; p > 0; p -= p & -p){
                if (bit[p] > best){
                    best = bit[p];
                }
            }

            h_max[i] = best.first + orientations[i].h; //melhor altura por baixo e atual por cima
            parent[i] = best.second; //Quem está por baixo

            if (h_max[i] > max_height){ //Atualizar a melhor torre global
                max_height = h_max[i];
                best_index = i;
            }
        }
        //Inserir grupo no vetor h_max, para os w mais pequenos os utilizarem
        for (int i = start; i < end; i++){
            pair<int, int> v = make_pair(h_max[i], i); //(altura máxima desta orientacao, indice)

            //Percorre todos os pedaços da árvore que contém a posição pos[i] 
            for (int p = pos[i]; p <= k; p += p & -p){
                if (v > bit[p]){ //Se o valor novo é melhor que o guardado, subsititui
                    bit[p] = v;
                }
            }

            start = end; //Passar ao grupo seguinte
        }
    }
    

    // Reconstrução do caminho a partir do topo até à base
    vector<OrientedBlock> tower; //Topo -> base
    int curr = best_index; //Começa na melhor torre
    while (curr != -1) {
        tower.push_back(orientations[curr]);
        curr = parent[curr];
    }

    // 1ª linha: altura máxima e número total de blocos usados
    cout << max_height << " " << tower.size() << "\n";

    // Seguintes m linhas: dimensões (w, l, h) de cada bloco, da base até ao topo
    for (int i = tower.size() - 1; i >= 0; i--) {
        cout << tower[i].w << " " << tower[i].l << " " << tower[i].h << "\n";
    }


    return 0;
}

