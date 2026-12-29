// Copyright (C) 2026 Lubos Dolezel
//
// Programs built with a 64-bit long double (-mlong-double-64, the only long double before Mac OS X 10.4) reach the
// streams through operator<<(long double) and operator>>(long double&) under the names of the 64-bit type, while the
// library itself is built with the 128-bit one. A 64-bit long double is a double in all but name: these are the
// double operators under those names.
#include <istream>
#include <ostream>

extern "C" std::ostream& darlingInsertLongDouble64(std::ostream* stream, double value) __asm__("__ZNSolsEe");
extern "C" std::istream& darlingExtractLongDouble64(std::istream* stream, double& value) __asm__("__ZNSirsERe");

std::ostream& darlingInsertLongDouble64(std::ostream* stream, double value)
{
	return *stream << value;
}

std::istream& darlingExtractLongDouble64(std::istream* stream, double& value)
{
	return *stream >> value;
}
