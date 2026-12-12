#include <iostream>
#include <cstdint>
#include <cstddef>

const size_t BYTE_COUNT = 132;
const size_t BITS_PER_BYTE = 8;
const size_t BIT_COUNT = BYTE_COUNT * BITS_PER_BYTE;
const size_t MAX_BIT_INDEX = BIT_COUNT - 1;

struct Something {
    uint8_t bytes[BYTE_COUNT];
};

bool get_bit(const Something& num, size_t bit) {
    size_t byte_index = bit / BITS_PER_BYTE;
    size_t bit_index = bit % BITS_PER_BYTE;

    return num.bytes[byte_index] >> bit_index & 1;
}

void set_bit(Something& num, size_t bit, bool value) {
    size_t byte_index = bit / BITS_PER_BYTE;
    size_t bit_index = bit % BITS_PER_BYTE;

    if (value) {
        num.bytes[byte_index] |= (1 << bit_index);
    } else {
        num.bytes[byte_index] &= ~(1 << bit_index); 
    }
}

void drop(Something& num, size_t bit) {
    if (bit >= BIT_COUNT) {
        return;
    }

    if (bit > 0) {
        bool found_zero = false;
        size_t right_zero = 0;
        for (size_t i = bit - 1; ; --i) {
            if (!get_bit(num, i)) {
                right_zero = i;
                found_zero = true;
                break;
            }
            if (i == 0) {
                break;
            }
        }

        if (found_zero) {
            for (size_t i = right_zero; i < bit - 1; ++i) {
                set_bit(num, i, get_bit(num, i + 1));
            }
            set_bit(num, bit - 1, false);
        }
    }
    if (bit < MAX_BIT_INDEX) {
        bool found_zero = false;
        size_t left_zero = MAX_BIT_INDEX;
        for (size_t i = bit + 1; i <= MAX_BIT_INDEX; ++i) {
            if (!get_bit(num, i)) {
                found_zero = true;
                left_zero = i;
                break;
            }
        }
        if (found_zero) {
            for (size_t i = left_zero; i > bit + 1; --i) {
                set_bit(num, i, get_bit(num, i - 1));
            }
            set_bit(num, bit + 1, false);
        }
    }

    set_bit(num, bit, true);
}

void print_bits(const Something& num, size_t cnt) {
    for (size_t i = cnt; i > 0; --i) {
        std::cout << get_bit(num, i - 1);
    }
    std::cout << '\n';
}


int main() {
    Something test {};
    const char* num = "010101110";
    size_t len_num = 9;

    for (size_t i = 0; i < len_num; ++i) {
        if (num[len_num - i - 1] == '1') {
            set_bit(test, i, true);
        }
    }

    print_bits(test, 9);
    drop(test, 4);
    print_bits(test, 9);

    return 0;
}
/*
        |
1052....43210
....110101110
....101010111
*/