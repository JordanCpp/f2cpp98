// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <iostream>
#include <Fallout/Engine.hpp>

int main(int argc, char* argv[])
{
    (void)argc;
    (void)argv;

    try
    {
        Fallout::Engine engine;
        engine.Run();
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what();
    }

    return 0;
}
