#include <iostream>
#include <vector>
#include <queue>

struct Block {
    int w;
    int l;
    int h;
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

int main() {
    
    vector<Block> blocks;

    parseInputData(blocks);


    return 0;
}