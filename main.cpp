#include <iostream>
#include <cstdint>
#include <cstddef>

struct Something {
    uint8_t bytes[132];
};

bool negative(const Something& num) {
    return (num.bytes[131] >> 4) & 1;
}

void good_bits(Something& num) {
    if (negative(num)) {
        num.bytes[131] |= 0b11100000;
    } else {
        num.bytes[131] &= 0b00011111;
    }
}

bool get_bit(const Something& num, size_t bit) {
    size_t byte_index = bit / 8;
    size_t bit_index = bit % 8;
    return num.bytes[byte_index] >> bit_index & 1;
}

void set_bit(Something& num, size_t bit, bool value) {
    if (value) {
        num.bytes[bit / 8] |= (1 << (bit % 8));
    } else {
        num.bytes[bit / 8] &= ~(1 << (bit % 8)); 
    }
}

void drop(Something& num, size_t bit) {
    if (bit >= 1053) {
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
    if (bit < 1052) {
        bool found_zero = false;
        size_t left_zero = 1052;
        for (size_t i = bit + 1; i <= 1052; ++i) {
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
    good_bits(num);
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

    good_bits(test);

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