module;

#include <array>
#include <cstdint>
#include <functional>

export module cpplox.vm;

import cpplox.chunk;
import cpplox.value;
import cpplox.io;

namespace cpplox {

export template <input in = std_input, output out = std_output, debug dbg = noop_debug>
class vm {
public:
    static constexpr std::size_t stack_max = 256;

    chunk* chunk_ { };
    std::uint8_t* ip_ { };
    std::array<value, stack_max> stack_ { };
    value* stack_top_;

    in in_;
    out out_;
    dbg dbg_;

    vm()
        : stack_top_(stack_.data()) { }

    ~vm() = default;

    // may throw cpplox::compile_error
    // may throw cpplox::runtime_error
    void interpret(chunk* chunk) {
        chunk_ = chunk;
        ip_ = chunk_->code_.data();
        return run();
    }

private:
    void run() {
        const auto read_byte = [&] { return *ip_++; };
        const auto read_constant = [&] { return chunk_->values_[read_byte()]; };
        const auto unary_op = [&](auto op) { push(op(pop())); };
        const auto binary_op = [&](auto op) {
            value b = pop();
            value a = pop();
            push(op(a, b));
        };

        while (true) {
            {
                dbg_.disassemble_stack(stack_.data(), stack_top_);
                dbg_.disassemble_instruction(chunk_, static_cast<std::size_t>(ip_ - chunk_->code_.data()));
            }

            switch (const auto instruction = static_cast<op>(read_byte())) {
            case op::constant: {
                value constant = read_constant();
                push(constant);
                break;
            }
            case op::add:
                binary_op(std::plus { });
                break;
            case op::subtract:
                binary_op(std::minus { });
                break;
            case op::multiply:
                binary_op(std::multiplies { });
                break;
            case op::divide:
                binary_op(std::divides { });
                break;
            case op::negate:
                unary_op(std::negate { });
                break;
            case op::return_: {
                out_.println("{}", pop());
                return;
            }
            }
        }
    }

    void push(value value) noexcept {
        *stack_top_ = std::move(value);
        ++stack_top_;
    }

    value pop() noexcept {
        --stack_top_;
        return std::move(*stack_top_);
    }
};

}  // namespace cpplox
