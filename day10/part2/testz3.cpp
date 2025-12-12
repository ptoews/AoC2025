#include <z3++.h>

using namespace z3;


void opt_example() {
    context c;
    optimize opt(c);
    expr x1 = c.int_const("x1");
    expr x2 = c.int_const("x2");
    expr x3 = c.int_const("x3");
    expr x4 = c.int_const("x4");
    expr x5 = c.int_const("x5");
    expr x6 = c.int_const("x6");
    opt.add(x5 + x6 == 3);
    opt.add(x2 + x6 == 5);
    opt.add(x3 + x4 + x5 == 4);
    opt.add(x1 + x2 + x4 == 7);
    opt.add(x1 >= 0);
    opt.add(x2 >= 0);
    opt.add(x3 >= 0);
    opt.add(x4 >= 0);
    opt.add(x5 >= 0);
    opt.add(x6 >= 0);
    optimize::handle h1 = opt.minimize(x1 + x2 + x3 + x4 + x5 + x6);
    if (sat == opt.check()) {
        std::cout << x1 << ": " << opt.lower(h1) << " " << "\n";
    }
}

int main() {
    opt_example();
}