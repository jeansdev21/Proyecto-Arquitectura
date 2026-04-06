#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

// Estructura para una linea de cache
struct CacheLine {
    bool valid = false;
    bool dirty = false; // Crucial para Write-Back 
    unsigned int tag = 0;
};

class CacheSimulator {
private:
    vector<CacheLine> cache;
    int num_lines;
    int line_size;
    
    // Metricas de rendimiento [cite: 21, 36]
    int memory_writes = 0;
    int cache_hits = 0;
    int cache_misses = 0;

public:
    CacheSimulator(int size_kb, int block_size) {
        num_lines = (size_kb * 1024) / block_size;
        line_size = block_size;
        cache.resize(num_lines);
    }

    // ESTRATEGIA: WRITE-THROUGH 
    void writeThrough(unsigned int address) {
        unsigned int index = (address / line_size) % num_lines;
        unsigned int tag = address / (line_size * num_lines);

        if (cache[index].valid && cache[index].tag == tag) {
            cache_hits++;
        } else {
            cache_misses++;
            cache[index].valid = true;
            cache[index].tag = tag;
        }
        // En Write-Through, SIEMPRE se escribe en memoria principal
        memory_writes++; 
    }

    // ESTRATEGIA: WRITE-BACK 
    void writeBack(unsigned int address) {
        unsigned int index = (address / line_size) % num_lines;
        unsigned int tag = address / (line_size * num_lines);

        if (cache[index].valid && cache[index].tag == tag) {
            cache_hits++;
            cache[index].dirty = true; // Marcamos como "sucia"
        } else {
            cache_misses++;
            // Si la linea que vamos a reemplazar esta sucia, escribimos en memoria
            if (cache[index].valid && cache[index].dirty) {
                memory_writes++;
            }
            cache[index].valid = true;
            cache[index].tag = tag;
            cache[index].dirty = true; // El nuevo dato tambien esta sucio
        }
    }

    void printStats(string strategy) {
        cout << "--- Resultados: " << strategy << " ---" << endl;
        cout << "Hits: " << cache_hits << endl;
        cout << "Misses: " << cache_misses << endl;
        cout << "Escrituras en Memoria Principal: " << memory_writes << endl;
        double hit_rate = (double)cache_hits / (cache_hits + cache_misses) * 100;
        cout << "Hit Rate: " << fixed << setprecision(2) << hit_rate << "%" << endl << endl;
    }

    void reset() {
        fill(cache.begin(), cache.end(), CacheLine());
        memory_writes = cache_hits = cache_misses = 0;
    }
};

int main() {
    // Ejemplo: Cache de 4KB con bloques de 64 bytes
    CacheSimulator sim(4, 64);
    
    // Trazas de direcciones (pueden ser datos sinteticos) [cite: 85]
    vector<unsigned int> addresses = {0x100, 0x104, 0x200, 0x100, 0x500, 0x100};

    // Probar Write-Through
    for (auto addr : addresses) sim.writeThrough(addr);
    sim.printStats("Write-Through");

    sim.reset();

    // Probar Write-Back
    for (auto addr : addresses) sim.writeBack(addr);
    sim.printStats("Write-Back");

    return 0;
}