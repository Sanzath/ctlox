module;

#include <cstdint>
#include <vector>

export module cpplox.chunk;

import cpplox.value;
import cpplox.error;

namespace cpplox {

export enum class op : std::uint8_t {
    constant,
    add,
    subtract,
    multiply,
    divide,
    negate,
    return_,
};

export struct constant_id {
    std::uint8_t index_;
};

export struct chunk {
    std::vector<std::uint8_t> code_;
    std::vector<int> lines_;

    std::vector<value> values_;

    void write(op op, int line) { write_impl(std::to_underlying(op), line); }

    void write(constant_id constant, int line) { write_impl(constant.index_, line); }

    constant_id add_constant(value value) {
        std::size_t index = values_.size();
        if (index > std::numeric_limits<std::uint8_t>::max()) {
            throw compile_error("Too many constants in one chunk.");
        }
        values_.push_back(value);
        return constant_id { static_cast<std::uint8_t>(index) };
    }

private:
    void write_impl(std::uint8_t byte, int line) {
        code_.push_back(byte);
        lines_.push_back(line);
    }
};

}  // namespace cpplox
