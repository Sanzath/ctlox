module;

#include <vector>

export module cpplox.chunk;

export namespace cpplox {

enum class opcode_t {
    _return,
};

struct chunk_t {
    std::vector<opcode_t> code_;
    std::vector<double> values_;
};

}  // namespace cpplox
