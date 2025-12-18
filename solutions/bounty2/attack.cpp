#include <iostream>
#include <vector>
#include <fstream>
#include <cstdint>
#include "pvac/pvac.hpp"

using namespace pvac;

void run_solver() {
    std::vector<Fp> powg_B;
    Fp accumulator = fp_from_u64(0);

    std::ifstream fpk("../../bounty2_data/pk.bin", std::ios::binary);
    if (fpk) {
        fpk.seekg(0x64, std::ios::beg);
        powg_B.resize(16384);
        fpk.read((char*)powg_B.data(), 16384 * sizeof(Fp));
        fpk.close();
    }

    auto process = [&](std::string path) {
        std::ifstream f(path, std::ios::binary | std::ios::ate);
        if (!f) return;
        size_t size = f.tellg();
        std::vector<char> buf(size);
        f.seekg(0, std::ios::beg);
        f.read(buf.data(), size);
        f.close();

        for (size_t i = 32; i <= size - sizeof(Edge); ++i) {
            Edge* e = reinterpret_cast<Edge*>(&buf[i]);
            if (e->idx < powg_B.size() && e->w.lo != 0 && (e->ch == SGN_P || e->ch == SGN_M)) {
                Fp term = fp_mul(e->w, powg_B[e->idx]);
                accumulator = (e->ch == SGN_P) ? fp_add(accumulator, term) : fp_sub(accumulator, term);
                i += sizeof(Edge) - 1;
            }
        }
    };

    process("../../bounty2_data/a.ct");
    process("../../bounty2_data/b.ct");

    std::cout << "Result (Dec): " << accumulator.lo << std::endl;
    printf("Result (Hex): 0x%016lx\n", accumulator.lo);
}

int main() {
    try {
        run_solver();
    } catch (...) {
        return 1;
    }
    return 0;
}
