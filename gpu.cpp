
#include <iostream>
#include <iomanip>
#include <vector>
#include <cstddef>
#include <array>
#include <sstream>
#include <fstream>
#include <regex>
#include <cstdint>

using namespace std;

template<typename T>
void printVector(const T& value) {
    std::cout << value;
}

std::array<bool, 8> BYTE_EMPTY = {0,0,0,0,0,0,0,0};
bool FLOW = true;

template<typename T>
void printVector(const std::vector<T>& vec) {
    std::cout << "[ ";
    for (const auto& v : vec) {
        printVector(v);       // recursive call
        std::cout << " ";
    }
    std::cout << "]";
}

void printArray(bool arr[], size_t size) {
    std::cout << "[ ";
    for (size_t i = 0; i < size; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "]\n";
}

class KILOBYTE 
{
public:
    std::vector<std::array<bool,8>> mem;
    KILOBYTE(int n) : mem(1024 * n) {
        for (auto& byte : mem) {
            byte.fill(0);
        }
    }
    std::array<bool,8> readByte(size_t addr, bool debug=false) {
        if (debug) {
            cout << "Address: " << addr << " -> ";
            printByte(mem[addr]);
        }
        return mem[addr];
    }
    void writeByte(size_t addr, const std::array<bool,8>& byte) {
        mem[addr] = byte;
    }
    void printByte(const std::array<bool,8>& byte) {
        for (bool b : byte) cout << b;
        cout << "\n";
    }
};
std::vector<std::string> split_multi(const std::string& str, const std::string& delimiters) {
    std::regex re("[" + delimiters + "]+"); 
    std::sregex_token_iterator it(str.begin(), str.end(), re, -1);
    std::sregex_token_iterator end;
    std::vector<std::string> tokens;
    for (; it != end; ++it) {
        if (!it->str().empty())
            tokens.push_back(it->str());
    }
    return tokens;
}

std::array<bool,4> intToByte(int n) {
    std::array<bool,4> bits = {0,0,0,0};
    for (int i = 3; i >= 0; --i) {
        bits[i] = (n >> (3-i)) & 1;  // MSB first
    }
    return bits;
}

int capture(string s, char pre) {
    std::stringstream ss(s);
    std::string token;
    while (ss >> token) {
        if (token[0] == pre) {
            int number = std::stoi(token.substr(1));
            return number;
        }
    }
    return 0;
}

std::array<bool,8> FBCC(const std::array<bool,4>& high, const std::array<bool,4>& low) {
    std::array<bool,8> result;
    // high nibble goes to bits 7..4, low nibble goes to bits 3..0
    for (int i = 0; i < 4; ++i) result[i] = high[i];      // bits 7..4 → high nibble (MSB first)
    for (int i = 0; i < 4; ++i) result[i + 4] = low[i];   // bits 3..0 → low nibble
    return result;
}

KILOBYTE IM(4);

class COMPILER 
{
public: 
    void compile(string program) {
        size_t addr = 0x0;

        std::ifstream file(program);

        if (!file) {
            std::cerr << "Unable to open file.\n";
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string contents = buffer.str();
        
        std::vector<std::string> instructions = split_multi(contents, "\n");

        for (size_t n = 0; n < instructions.size(); n++) {
            string instruction = instructions[n];
            std::vector<std::string> op = split_multi(instruction, " ,");
            string header = op[0]; op.erase(op.begin());
            std::array<bool, 4> X1;

            cout << header << endl;

            if (header == "MOV") 
            { 
                X1 = std::array<bool, 4>{0, 0, 0, 0}; 
                std::array<bool, 4> X2 = intToByte(capture(op[0], 'R'));
                std::array<bool, 4> X3{};
                std::array<bool, 4> X4 = intToByte(capture(op[1], '#'));

                IM.writeByte(addr, FBCC(X1, X2));
                IM.writeByte(addr + 0x1, FBCC(X3, X4));

                IM.readByte(addr, true);
                IM.readByte(addr + 0x1, true);

                addr += 0x2;
            }
            else if (header == "ADD") 
            { 
                X1 = std::array<bool, 4>{0, 0, 0, 1}; 
                std::array<bool, 4> X2 = intToByte(capture(op[0], 'R'));
                std::array<bool, 4> X3 = intToByte(capture(op[1], 'R'));
                std::array<bool, 4> X4 = intToByte(capture(op[2], 'R'));
                
                IM.writeByte(addr, FBCC(X1, X2));
                IM.writeByte(addr + 0x1, FBCC(X3, X4));

                IM.readByte(addr, true);
                IM.readByte(addr + 0x1, true);

                addr += 0x2;
            }
            else if (header == "PUT") 
            {
                X1 = std::array<bool, 4>{0, 0, 1, 0}; 
                std::array<bool, 4> X2 = intToByte(capture(op[0], 'R'));
                std::array<bool, 4> X3 = {0,0,0,0};
                std::array<bool, 4> X4 = {0,0,0,0};
                
                IM.writeByte(addr, FBCC(X1, X2));
                IM.writeByte(addr + 0x1, FBCC(X3, X4));

                IM.readByte(addr, true);
                IM.readByte(addr + 0x1, true);

                addr += 0x2;
            }
            else if (header == "END;")
            {
                std::array<bool, 8> X1 = {1,1,1,1,1,1,1,1};
                std::array<bool, 8> X2 = {1,1,1,1,1,1,1,1};

                IM.writeByte(addr, X1);
                IM.writeByte(addr + 0x1, X2);

                IM.readByte(addr, true);
                IM.readByte(addr + 0x1, true);
            }
        }
    }
};

std::array<bool, 8> byteToBits(uint8_t b) {
    std::array<bool, 8> bits{};
    for (int i = 7; i >= 0; --i) {
        bits[i] = (b >> i) & 1;
    }
    return bits;
}

uint8_t bitsToByte(const std::array<bool, 8>& bits) {
    uint8_t b = 0;
    for (int i = 7; i >= 0; --i) {
        b |= bits[i] << i;
    }
    return b;
}

std::pair<std::array<bool,4>, std::array<bool,4>> BYTE2FB(const std::array<bool,8>& byte) {
    std::array<bool,4> high{};
    std::array<bool,4> low{};

    for (int i = 0; i < 4; ++i) high[i] = byte[i];
    for (int i = 0; i < 4; ++i) low[i] = byte[i + 4];

    return {high, low};
}

std::pair<bool,bool> BIT1A(bool bit0, bool bit1, bool cin) {
    bool sum = bit0 ^ bit1 ^ cin;
    bool carry = (bit0 && bit1) || (cin && (bit0 ^ bit1));
    return {sum, carry};
}

struct Bit8Result {
    std::array<bool,8> bits;
    bool carry;
};

Bit8Result BIT8A(const std::array<bool,8>& a, const std::array<bool,8>& b, bool cin = false) {
    std::array<bool,8> result{};
    bool carry = cin;
    for (int i = 7; i >= 0; --i) {           // loop from MSB → LSB
        auto [sum, c] = BIT1A(a[i], b[i], carry);
        result[i] = sum;
        carry = c;
    }
    return {result, carry};
}

bool B1COMPARE(bool a, bool b) {
    return (a && b) || (!a && !b);
}

bool B4COMPARE(const std::array<bool, 4>& a, const std::array<bool, 4>& b) {
    return B1COMPARE(a[0], b[0])
        && B1COMPARE(a[1], b[1])
        && B1COMPARE(a[2], b[2])
        && B1COMPARE(a[3], b[3]);
}

class GPU {
public:
    std::array<bool, 8> PC{};
    std::array<std::array<bool, 8>, 3> R{};
    std::pair<std::array<bool, 8>, std::array<bool, 8>> IR{};

    void tick() {
        size_t addr = 0;
        for (int i = 0; i < 8; ++i) {
            addr |= (PC[i] << (7 - i)); // MSB first
        }

        std::array<bool,8> IB0 = IM.readByte(addr, false);
        std::array<bool,8> IB1 = IM.readByte(addr+1, false);

        Bit8Result incrementResult = BIT8A(PC, byteToBits(2));
        PC = incrementResult.bits;
        if (incrementResult.carry) {
            PC.fill(0);
        }

        IR = {IB0, IB1};
    }
};

void printNibble(std::array<bool, 4> nibble, string p) {
    cout << p;
    for (int i = 3; i >= 0; --i) {  
        std::cout << nibble[i];
    }
    std::cout << '\n';
}

size_t NTI(const std::array<bool,4>& nibble) {
    size_t value = 0;
    for (int i = 3; i >= 0; --i) {
        value |= (nibble[i] << (3 - i));  
    }
    return value;
}


int byteToInt(const std::array<bool,8>& byte) {
    int value = 0;
    for (int i = 7; i >= 0; --i) {
        value |= (byte[i] << (7 - i));  // MSB first
    }
    return value;
}

class C_UNIT : public GPU
{
public:
    void tick() {
        GPU::tick();

        std::pair<std::array<bool, 4>, std::array<bool, 4>> instructionB0 = BYTE2FB(IR.first);
        std::pair<std::array<bool, 4>, std::array<bool, 4>> instructionB1 = BYTE2FB(IR.second);

        std::array<bool, 4> OPCODE = instructionB0.first;

        if (OPCODE != BYTE2FB(BYTE_EMPTY).first) {
            printNibble(OPCODE, "OPCODE : ");
        }

        if (B4COMPARE(OPCODE, std::array<bool, 4>{0, 0, 0, 0})) {
            std::array<bool, 4> DESTIN = instructionB0.second;
            std::array<bool, 4> SOURCE = instructionB1.first;
            std::array<bool, 4> IMMEDI = instructionB1.second;
            
            R[NTI(DESTIN)] = FBCC(IMMEDI, std::array<bool, 4>{0, 0, 0, 0});
        } else if (B4COMPARE(OPCODE, std::array<bool, 4>{0, 0, 0, 1})) {
            std::array<bool, 4> DESTIN = instructionB0.second;
            std::array<bool, 4> SRC001 = instructionB1.first;
            std::array<bool, 4> SRC002 = instructionB1.second;

            Bit8Result SUM = BIT8A(R[NTI(SRC001)], R[NTI(SRC002)], 0);
            R[NTI(DESTIN)] = SUM.bits;
        } else if (B4COMPARE(OPCODE, std::array<bool, 4>{0, 0, 1, 0})) {
            std::array<bool, 4> PREG = instructionB0.second;
            cout << byteToInt(R[NTI(PREG)]) << endl;
        } else if (B4COMPARE(OPCODE, std::array<bool, 4>{1, 1, 1, 1})) {
            FLOW = false;
        }
    }
};

int main() { // Compiler
    string program; cout << "> "; cin >> program;
    COMPILER comp; comp.compile(program);

    GPU gpu;
    C_UNIT c_unit;

    while(FLOW)
    {
        gpu.tick();
        c_unit.tick();
    }

    return 0;
}
