module;

#include <format>
#include <print>
#include <string_view>

export module cpplox.io;

import cpplox.chunk;
import cpplox.value;

namespace cpplox {

export template <typename T>
concept input = true;

export template <typename T>
concept output = true;

export template <typename T>
concept debug
    = requires(T const dbg, chunk const* chunk, std::string_view name, std::size_t offset, value const* value_ptr) {
          dbg.disassemble_stack(value_ptr, value_ptr);
          dbg.disassemble_chunk(chunk, name);
          dbg.disassemble_instruction(chunk, offset);
      };

export struct std_input { };

export struct std_output {
    template <typename... Args>
    static void println(std::format_string<Args...> fmt, Args&&... args) {
        std::println(fmt, static_cast<Args&&>(args)...);
    }
};

export struct std_debug {
    static void disassemble_stack(value const* begin, value const* end) {
        std::println("          {}", std::ranges::subrange(begin, end));
    }

    static void disassemble_chunk(chunk const* chunk, std::string_view name) {
        std::println("== {} ==", name);
        for (std::size_t offset = 0; offset < chunk->code_.size();) {
            offset = disassemble_instruction(chunk, offset);
        }
    }

    static std::size_t disassemble_instruction(chunk const* chunk, std::size_t offset) {
        static constexpr auto constant_instruction
            = [](std::string_view name, cpplox::chunk const* chunk, std::size_t offset) {
                  std::uint8_t constant = chunk->code_[offset + 1];
                  std::println("{:16} {:4} '{}'", name, constant, chunk->values_[constant]);
                  return offset + 2;
              };

        static constexpr auto simple_instruction
            = [](std::string_view name, cpplox::chunk const* chunk, std::size_t offset) {
                  std::println("{}", name);
                  return offset + 1;
              };

        std::print("{:04d} ", offset);
        if (offset > 0 && chunk->lines_[offset] == chunk->lines_[offset - 1]) {
            std::print("   | ");
        } else {
            std::print("{:4d} ", chunk->lines_[offset]);
        }

        const auto instruction = static_cast<op>(chunk->code_[offset]);
        switch (instruction) {
        case op::constant:
            return constant_instruction("op::constant", chunk, offset);
        case op::add:
            return simple_instruction("op::add", chunk, offset);
        case op::subtract:
            return simple_instruction("op::subtract", chunk, offset);
        case op::multiply:
            return simple_instruction("op::multiply", chunk, offset);
        case op::divide:
            return simple_instruction("op::divide", chunk, offset);
        case op::negate:
            return simple_instruction("op::negate", chunk, offset);
        case op::return_:
            return simple_instruction("op::return_", chunk, offset);
        default:
            std::println("Unknown opcode {}", std::to_underlying(instruction));
            return offset + 1;
        }
    }
};

export struct noop_debug {
    static void disassemble_stack(value const* begin, value const* end) { }
    static void disassemble_chunk(chunk const* chunk, std::string_view name) { }
    static void disassemble_instruction(chunk const* chunk, std::size_t offset) { }
};

static_assert(input<std_input>);
static_assert(output<std_output>);
static_assert(debug<std_debug>);
static_assert(debug<noop_debug>);

}  // namespace cpplox
