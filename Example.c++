#include <iostream>
#include <vector>
#include <ctime>
#include <sstream>
#include <iomanip>
// Nota: En un proyecto real, incluirías <openssl/sha.h>

using namespace std;

// Clase para representar un bloque individual
class Block {
public:
    int index;
    long long timestamp;
    string data;
    string previousHash;
    string hash;
    int nonce;

    Block(int idx, const string& d) : index(idx), data(d) {
        timestamp = time(nullptr);
        nonce = 0;
        hash = calculateHash();
    }

    // Simulación de cálculo de Hash (SHA-256 conceptual)
    string calculateHash() const {
        stringstream ss;
        ss << index << timestamp << data << previousHash << nonce;
        // Aquí se aplicaría la función SHA256 real
        return "hash_simulado_" + ss.str().substr(0, 10); 
    }

    // Minería básica (Prueba de trabajo)
    void mineBlock(int difficulty) {
        string target(difficulty, '0');
        while (hash.substr(0, difficulty) != target) {
            nonce++;
            hash = calculateHash();
        }
        cout << "Bloque minado: " << hash << endl;
    }
};

// Clase para gestionar la cadena
class Blockchain {
public:
    vector<Block> chain;
    int difficulty;

    Blockchain() {
        chain.emplace_back(0, "Bloque Génesis");
        difficulty = 2; // Dificultad baja para el ejemplo
    }

    void addBlock(string data) {
        Block newBlock(chain.size(), data);
        newBlock.previousHash = chain.back().hash;
        newBlock.mineBlock(difficulty);
        chain.push_back(newBlock);
    }
};

int main() {
    Blockchain miMoneda;

    cout << "Minando bloque 1..." << endl;
    miMoneda.addBlock("Transaccion: A envia 10 BTC a B");

    cout << "Minando bloque 2..." << endl;
    miMoneda.addBlock("Transaccion: B envia 5 BTC a C");

    return 0;
}
