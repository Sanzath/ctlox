import cpplox.chunk;
import cpplox.value;
import cpplox.vm;
import cpplox.io;

int main(int argc, char* argv[]) {
    using cpplox::op;

    cpplox::vm<cpplox::std_input, cpplox::std_output, cpplox::std_debug> vm;
    cpplox::chunk chunk;

    auto constant = chunk.add_constant(1.2);
    chunk.write(op::constant, 123);
    chunk.write(constant, 123);

    constant = chunk.add_constant(3.4);
    chunk.write(op::constant, 123);
    chunk.write(constant, 123);

    chunk.write(op::add, 123);

    constant = chunk.add_constant(5.6);
    chunk.write(op::constant, 123);
    chunk.write(constant, 123);

    chunk.write(op::divide, 123);
    chunk.write(op::negate, 123);

    chunk.write(op::return_, 123);

    cpplox::std_debug { }.disassemble_chunk(&chunk, "test chunk");

    vm.interpret(&chunk);

    return 0;
}
