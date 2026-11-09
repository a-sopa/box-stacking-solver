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
    vector<int> dp(n_orient);
    vector<int> parent(n_orient, -1);

    int max_height = 0;
    int best_index = 0;

    for (int i = 0; i < n_orient; i++) {
        int wi = orientations[i].w;
        int li = orientations[i].l;
        int hi = orientations[i].h;
        
        dp[i] = hi; // Inicializa com a altura do próprio bloco
    
        for (int j = 0; j < i; j++) {
            //A base de j tem de ser estritamente maior que a de i
            if (orientations[j].w > wi && orientations[j].l > li) {
                if (dp[j] + hi > dp[i]) {
                    dp[i] = dp[j] + hi;
                    parent[i] = j;
                }
            }
        }
        // Atualiza a altura máxima da torre
        if (dp[i] > max_height) {
            max_height = dp[i];
            best_index = i;
        }
    }

    // Reconstrução do caminho a partir do topo até à base
    vector<OrientedBlock> tower;
    int curr = best_index;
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

