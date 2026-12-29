#include "parselib.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

static bool Read(ParseLi::Dict &dict, const std::string &text)
{
	std::istringstream input(text);
	return ParseLi::ReadConfig(input, &dict);
}

template <typename Write>
static bool Rejects(Write write)
{
	try {
		write();
	} catch (const std::invalid_argument &) {
		return true;
	}
	return false;
}

#define CHECK(condition) do { \
	if (!(condition)) { \
		std::cerr << "Failed at line " << __LINE__ << ": " #condition << '\n'; \
		return 1; \
	} \
} while (false)

int main()
{
	ParseLi::Dict dict;
	CHECK(!Read(dict, "ENFORCE mode FAST\nmode SLOW\n"));
	CHECK(dict.GetString("mode") == "FAST");
	CHECK(Read(dict, "enforce mode  \tFAST # same value\nmode FAST\n"));
	CHECK(!Read(dict, "ENFORCE mode SLOW\n"));
	CHECK(!Read(dict, "mode fast"));
	CHECK(dict.add("mode", "FAST"));
	CHECK(!dict.add("mode", "SLOW"));
	dict.set("mode", "FAST");
	dict.try_set("mode", "FAST");
	CHECK(Rejects([&] { dict.set("mode", "SLOW"); }));
	CHECK(Rejects([&] { dict.try_set("mode", "SLOW"); }));
	CHECK(dict.GetString("mode") == "FAST");

	// A matching existing string becomes protected. A mismatch leaves it alone.
	CHECK(Read(dict, "color blue\ncolor red\n"));
	CHECK(dict.GetString("color") == "blue");
	CHECK(!Read(dict, "enforce color red\n"));
	CHECK(dict.GetString("color") == "blue");
	CHECK(!dict.add("color", "blue"));
	CHECK(!dict.add("color", "red"));
	dict.try_set("color", "red");
	CHECK(dict.GetString("color") == "blue");
	dict.set("color", "green");
	CHECK(Read(dict, "ENFORCE color green"));
	CHECK(Rejects([&] { dict.set("color", "red"); }));

	ParseLi::Dict copy(dict);
	CHECK(!Read(copy, "mode SLOW\n"));
	ParseLi::Dict assigned;
	CHECK(Read(assigned, "enforce old previous\n"));
	assigned = dict;
	CHECK(Rejects([&] { assigned.set("color", "red"); }));
	CHECK(assigned.add("old", "new"));
	CHECK(dict.GetString("color") == "green");

	// A numeric-looking enforced value is still a string.
	CHECK(Read(dict, "enforce limit 5\n"));
	CHECK(!dict.CheckInt("limit") && !dict.CheckDouble("limit"));
	CHECK(Read(dict, "limit 6\nlimit 7.5\n"));
	CHECK(dict.GetInt("limit") == 6 && dict.GetDouble("limit") == 7.5);
	dict.set("limit", 8);
	dict.set("limit", 9.5);
	CHECK(dict.GetInt("limit") == 8 && dict.GetDouble("limit") == 9.5);
	CHECK(dict.GetString("limit") == "5");

	// Run from src to use the example fixtures. Protection crosses includes both ways.
	ParseLi::Dict included;
	CHECK(Read(included, "include Vacuum.in\nBOUNDARIES FREE\n"));
	CHECK(included.CheckDouble("VAC_PRESS"));
	CHECK(!Read(included, "BOUNDARIES WALL\n"));
	CHECK(included.GetString("BOUNDARIES") == "FREE");
	ParseLi::Dict parent;
	CHECK(!Read(parent, "enforce BOUNDARIES WALL\nINCLUDE Vacuum.in\nafter skipped\n"));
	CHECK(!parent.CheckString("after"));
	CHECK(parent.GetString("BOUNDARIES") == "WALL");
	// Example.in defines TIMESCHEME before its ordinary CASE definition conflicts.
	ParseLi::Dict ordinary;
	CHECK(!Read(ordinary, "enforce CASE OTHER\ninclude Example.in\n"));
	CHECK(ordinary.CheckString("TIMESCHEME"));
	CHECK(ordinary.GetString("CASE") == "OTHER");

	CHECK(!Read(dict, "ENFORCE\n"));
	CHECK(!Read(dict, "enforce missing"));
	CHECK(!Read(dict, "ENFORCE missing \t # no value\n"));
	CHECK(!Read(dict, "enforce missing#comment\n"));
	CHECK(!dict.CheckString("missing"));
	std::cout << "ENFORCE tests passed\n";
}
