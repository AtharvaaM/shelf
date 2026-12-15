#pragma once
#include "library.hpp"
#include <string>
#include <iostream>

bool runCommand(library& lib, const std::string& line, std::ostream& out = std::cout);