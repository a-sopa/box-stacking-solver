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
    return (a.w * a.l) > (b.w * b.l);
}

int main() {
    
    vector<Block> blocks;

    parseInputData(blocks);

    vector<OrientedBlock> orientations;

    int size = blocks.size();

    for (int i = 0; i < size; i++) {
        int a = blocks[i].w;
        int b = blocks[i].l;
        int c = blocks[i].h;

        // As 6 orientações possíveis baseadas nas permutações das dimensões
        //Altura é c
        orientations.push_back({a, b, c, i});
        orientations.push_back({b, a, c, i});

        //Altura é b
        orientations.push_back({a, c, b, i});
        orientations.push_back({c, a, b, i});

        //Altura é a
        orientations.push_back({b, c, a, i});
        orientations.push_back({c, b, a, i});
    }

    sort(orientations.begin(), orientations.end(), compareOrientations);

    int n_orient = orientations.size();
    vector<int> dp(n_orient);
    vector<int> parent(n_orient, -1);

    int max_height = 0;
    int best_index = 0;

    for (int i = 0; i < n_orient; i++) {
        
        dp[i] = orientations[i].h; // Inicializa com a altura do próprio bloco
    
        for (int j = 0; j < i; j++) {
            //A base de j tem de ser estritamente maior que a de i
            if (orientations[j].w > orientations[i].w && orientations[j].l > orientations[i].l) {
                if (dp[j] + orientations[i].h > dp[i]) {
                    dp[i] = dp[j] + orientations[i].h;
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

