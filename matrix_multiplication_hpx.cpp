#include <hpx/algorithm.hpp>
#include <hpx/execution.hpp>
#include <hpx/init.hpp>

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>

namespace {

using value_type = std::int64_t;

void print_matrix(std::vector<value_type> const& matrix, std::size_t rows,
    std::size_t cols, char const* name)
{
    std::cout << "\nMatrix " << name << ":\n";
    for (std::size_t i = 0; i < rows; ++i)
    {
        for (std::size_t j = 0; j < cols; ++j)
        {
            std::cout << matrix[i * cols + j] << ' ';
        }
        std::cout << '\n';
    }
}

bool verify_result(std::vector<value_type> const& A, std::vector<value_type> const& B,
    std::vector<value_type> const& C, std::size_t rowsA, std::size_t colsA,
    std::size_t colsB)
{
    for (std::size_t i = 0; i < rowsA; ++i)
    {
        for (std::size_t j = 0; j < colsB; ++j)
        {
            value_type expected = 0;
            for (std::size_t k = 0; k < colsA; ++k)
            {
                expected += A[i * colsA + k] * B[k * colsB + j];
            }

            if (C[i * colsB + j] != expected)
            {
                std::cout << "verification failed at (" << i << ", " << j
                          << "): expected=" << expected
                          << ", got=" << C[i * colsB + j] << '\n';
                return false;
            }
        }
    }

    return true;
}

int hpx_main(hpx::program_options::variables_map& vm)
{
    std::size_t const rowsA = vm["n"].as<std::size_t>();
    std::size_t const colsA = vm["m"].as<std::size_t>();
    std::size_t const rowsB = colsA;
    std::size_t const colsB = vm["k"].as<std::size_t>();

    value_type const lower = vm["lower"].as<value_type>();
    value_type const upper = vm["upper"].as<value_type>();

    unsigned int seed = std::random_device{}();
    if (vm.count("seed"))
    {
        seed = vm["seed"].as<unsigned int>();
    }

    bool const print = vm.count("print") != 0;
    bool const verify = vm.count("no-verify") == 0;

    std::vector<value_type> A(rowsA * colsA);
    std::vector<value_type> B(rowsB * colsB);
    std::vector<value_type> C(rowsA * colsB);

    std::mt19937 random_engine(seed);
    std::uniform_int_distribution<value_type> distribution(lower, upper);
    auto generator = [&]() { return distribution(random_engine); };

    hpx::ranges::generate(A, generator);
    hpx::ranges::generate(B, generator);

    hpx::experimental::for_loop(hpx::execution::par, std::size_t{0}, rowsA,
        [&](std::size_t i) {
            hpx::experimental::for_loop(std::size_t{0}, colsB, [&](std::size_t j) {
                value_type sum = 0;
                for (std::size_t k = 0; k < colsA; ++k)
                {
                    sum += A[i * colsA + k] * B[k * colsB + j];
                }
                C[i * colsB + j] = sum;
            });
        });

    std::cout << "Computed C = A x B with dimensions (" << rowsA << "x" << colsA
              << ") * (" << rowsB << "x" << colsB << ")\n";
    std::cout << "seed=" << seed << ", range=[" << lower << ", " << upper << "]\n";

    if (verify)
    {
        if (verify_result(A, B, C, rowsA, colsA, colsB))
        {
            std::cout << "verification passed\n";
        }
        else
        {
            return hpx::local::finalize();
        }
    }

    if (print)
    {
        print_matrix(A, rowsA, colsA, "A");
        print_matrix(B, rowsB, colsB, "B");
        print_matrix(C, rowsA, colsB, "C");
    }

    return hpx::local::finalize();
}

}    // namespace

int main(int argc, char* argv[])
{
    using namespace hpx::program_options;

    options_description cmdline("usage: " HPX_APPLICATION_STRING " [options]");
    // clang-format off
    cmdline.add_options()
        ("n", value<std::size_t>()->default_value(512),
            "Number of rows of matrix A")
        ("m", value<std::size_t>()->default_value(512),
            "Number of columns of matrix A and rows of matrix B")
        ("k", value<std::size_t>()->default_value(512),
            "Number of columns of matrix B")
        ("seed,s", value<unsigned int>(),
            "Random seed for matrix generation")
        ("lower", value<value_type>()->default_value(0),
            "Lower bound for generated values")
        ("upper", value<value_type>()->default_value(10),
            "Upper bound for generated values")
        ("print,p", "Print matrices")
        ("no-verify", "Disable verification with serial multiplication");
    // clang-format on

    hpx::local::init_params init_args;
    init_args.desc_cmdline = cmdline;

    return hpx::local::init(hpx_main, argc, argv, init_args);
}
