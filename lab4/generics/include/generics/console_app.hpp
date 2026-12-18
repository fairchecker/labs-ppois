#pragma once

#include <iosfwd>

namespace generics {

/// Run one interactive session. Input and output can be redirected for tests.
class ConsoleApp {
public:
    int Run(std::istream& input, std::ostream& output) const;
};

}  // namespace generics
