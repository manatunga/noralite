/// @file test_helpers.hpp
/// @brief Lightweight assertion macros for dependency-free CTest unit and integration suites.

#pragma once

#include <cstdlib>
#include <format>
#include <iostream>

#define EXPECT_TRUE(cond)                                                                             \
    do                                                                                                \
    {                                                                                                 \
        if (!(cond))                                                                                  \
        {                                                                                             \
            std::cerr << std::format("FAIL [{}:{}]: expected true: {}\n", __FILE__, __LINE__, #cond); \
            std::exit(1);                                                                             \
        }                                                                                             \
    } while (false)

#define EXPECT_EQ(actual, expected)                                                               \
    do                                                                                            \
    {                                                                                             \
        const auto &act_val_ = (actual);                                                          \
        const auto &exp_val_ = (expected);                                                        \
        if (act_val_ != exp_val_)                                                                 \
        {                                                                                         \
            std::cerr << std::format("FAIL [{}:{}]: {} != {} (got {}, expected {})\n",            \
                                     __FILE__, __LINE__, #actual, #expected, act_val_, exp_val_); \
            std::exit(1);                                                                         \
        }                                                                                         \
    } while (false)

#define EXPECT_HEX_EQ(actual, expected)                                                            \
    do                                                                                             \
    {                                                                                              \
        const auto act_val_ = (actual);                                                            \
        const auto exp_val_ = (expected);                                                          \
        if (act_val_ != exp_val_)                                                                  \
        {                                                                                          \
            std::cerr << std::format("FAIL [{}:{}]: {} != {} (got 0x{:08x}, expected 0x{:08x})\n", \
                                     __FILE__, __LINE__, #actual, #expected, act_val_, exp_val_);  \
            std::exit(1);                                                                          \
        }                                                                                          \
    } while (false)
