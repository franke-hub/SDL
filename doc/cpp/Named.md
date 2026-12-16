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
//       ~/doc/cpp/Named.md
//
// Purpose-
//       Named.h reference manual
//
// Last change date-
//       2026/11/06
//
-------------------------------------------------------------------------- -->
###### Defined in header <pub/Named.h>
## pub::Named

Named adds a name to a class.
A class gets a name by also deriving from Named.

For example, [Thread::debug](./pub_thread.md#debug) includes the name of a
Thread that's also Named.

| Method | Purpose |
|--------|---------|
| [constructor](#constructor) | Create the Named object, optionally specifying its name. |
| [get_name](#get_name) | Get the name. |
| [set_name](#set_name) | Set the name. |

<!-- ===================================================================== -->
---
#### <a id="constructor">pub::Named::Named();</a>
#### pub::Named::Named(const std::string name);

Creates the Named object with the specified `name`.
The default name is the empty string.

---
#### <a id="get_name">std::string pub::Named::get_name() const;</a>

Return value: (A copy of) the name.

---
#### <a id="set_name">void pub::Named::set_name(const std::string name);</a>

Sets the name.

<!-- ===================================================================== -->
#### Example

```cpp
#include <cstdio>
#include <pub/Named.h>
#include <pub/Thread.h>

class MyThread : public pub::Thread, public pub::Named {
public:
   MyThread( void ) : Thread(), Named("MyThread") {}

virtual void
   run( void ) override
{  printf("%s running\n", get_name().c_str()); }
}; // class MyThread

int main() {
   MyThread t;
   t.start();
   t.join();
}
```

---
[Back](./REFERENCE.md)
