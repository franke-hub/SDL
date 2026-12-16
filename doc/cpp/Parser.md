<!-- -------------------------------------------------------------------------
//
//       Copyright (c) 2026 Frank Eskesen.
//
//       This file is free content, distributed under cc by-sa version 4.0
//       with attribution required.
//       (See accompanying file LICENSE.BY_SA-4.0 or the original contained
//       within https://creativecommons.org/licenses/by-sa/4.0/us/legalcode)
//
// SPDX-License-Identifier: CC-BY-SA-4.0
//----------------------------------------------------------------------------
//
// Title-
//       ~/doc/cpp/Parser.md
//
// Purpose-
//       Parser.h reference manual
//
// Last change date-
//       2026/11/06
//
-------------------------------------------------------------------------- -->
###### Defined in header <pub/Parser.h>
## pub::Parser

A Parser loads a parameter file, then provides the parameter values.

#### Parameter file format

```
; Comment lines begin with semicolons.
name1 = value one              ; Comments may follow declarations
"name two" = ' value, with leading and trailing blanks '
name3                          ; (The value is "")

[section name]
name1 = value in a section
```

- A parameter declaration is `name {= {value}}`. The default value is "".
- Leading and trailing blanks are removed from *unquoted* names and values.
(Only spaces are blanks. Tab characters are not removed.)
- A quoted name or value (in `'` or `"` quotes) is used exactly as written
between the quotes, including any leading and trailing blanks.
Quotes also allow other special characters, such as semicolons.
- `[section name]` begins a section. Blanks are significant in section
names. Parameters declared before any section are in the unnamed
section.
- A section name may be repeated. Its parameters are added to the earlier
section.
- A parameter name may be repeated within a section using `name=`, which
replaces the earlier value.

Usage notes:
- Parse errors are written to stderr, with their line numbers.
- Returned `const char*` values must not be modified or freed. They remain
valid until the Parser is reopened, closed or deleted.

| Method | Purpose |
|--------|---------|
| [constructor](#constructor) | Create the Parser, optionally loading a file. |
| [destructor](#destructor) | Delete the Parser. |
| [close](#close) | Reset the Parser, removing all parameters. |
| [debug](#debug) | Display the loaded parameters. |
| [get_next(sect)](#get_next-sect) | Get the next section name. |
| [get_next(sect, parm)](#get_next-parm) | Get the next parameter name. |
| [get_value](#get_value) | Get a parameter value. |
| [open](#open) | Load a parameter file. |

<!-- ===================================================================== -->
---
#### <a id="constructor">pub::Parser::Parser(const char* file_name= nullptr);</a>
#### pub::Parser::Parser(std::string file_name);

Creates the Parser and, if `file_name` is specified, loads that file.
(See [open](#open).)

---
#### <a id="destructor">pub::Parser::~Parser();</a>

Deletes the Parser.

---
#### <a id="close">void pub::Parser::close();</a>

Resets the Parser, removing all sections and parameters.

---
#### <a id="debug">void pub::Parser::debug() const;</a>

Displays the loaded sections and parameters on stdout.

---
#### <a id="get_next-sect">const char* pub::Parser::get_next(const char* sect) const;</a>

Return value: The name of the section after section `sect`, or nullptr if
there is none.

If `sect` is nullptr, the first section's name is returned.
The first section is the unnamed section, whose name is "".

---
#### <a id="get_next-parm">const char* pub::Parser::get_next(const char* sect, const char* parm) const;</a>

Return value: The name of the parameter after parameter `parm` in section
`sect`, or nullptr if there is none.

If `parm` is nullptr, the section's first parameter name is returned.
If `sect` is nullptr, the unnamed section is used.

---
#### <a id="get_value">const char* pub::Parser::get_value(const char* sect, const char* parm) const;</a>
#### const char* pub::Parser::get_value(std::string sect, std::string parm) const;

Return value: The value of parameter `parm` in section `sect`, or nullptr
if there's no such parameter.

If `sect` is nullptr, the unnamed section is used.

---
#### <a id="open">long pub::Parser::open(const char* file_name= nullptr);</a>
#### long pub::Parser::open(std::string file_name);

Return value: The number of errors. Zero indicates success.

Resets the Parser, then loads the parameter file `file_name`.
If `file_name` is nullptr, the Parser is only reset and 0 is returned.
If the file can't be opened, an error message is written and 1 is
returned.

<!-- ===================================================================== -->
#### Example

```cpp
#include <cstdio>
#include <pub/Parser.h>

int main() {
   pub::Parser parser("sample.ini");

   // Display every section and parameter
   for(const char* sect= parser.get_next(nullptr); sect;
       sect= parser.get_next(sect)) {
     printf("[%s]\n", sect);
     for(const char* parm= parser.get_next(sect, nullptr); parm;
         parm= parser.get_next(sect, parm))
       printf("%s=%s\n", parm, parser.get_value(sect, parm));
   }
}
```

---
[Back](./REFERENCE.md)
