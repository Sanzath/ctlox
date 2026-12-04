module;

#include <stdexcept>

export module cpplox.error;

namespace cpplox {

export struct compile_error : std::logic_error {
    using std::logic_error::logic_error;
};

export struct runtime_error : std::runtime_error {
    using std::runtime_error::runtime_error;
};

}  // namespace cpplox
