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
//       ~/doc/cpp/Properties.md
//
// Purpose-
//       Properties.h reference manual
//
// Last change date-
//       2026/11/06
//
-------------------------------------------------------------------------- -->
###### Defined in header <pub/Properties.h>
## pub::Properties

Properties is a map of name/value string pairs.

Usage notes:
- Property names are case insensitive: "Name", "NAME" and "name" are the
same property.
- Methods that find no property either return nullptr or throw a
pub::IndexException, as described for each method.
- Returned `const char*` values remain valid until that property is
removed or the Properties object is reset or deleted.
- Properties objects cannot be copied.

Types:
- `typedef std::map<string, string, utility::op_lt_istr> Map_t;` The
underlying map type.
- `typedef Map_t::const_iterator MapIter_t;` The iterator type.
An iterator's `first` is the property name and its `second` is the
value.

| Method | Purpose |
|--------|---------|
| [constructor](#constructor) | Create an empty Properties object. |
| [begin](#begin) | Get the begin iterator. |
| [end](#end) | Get the end iterator. |
| [get_property(name)](#get_property) | Get a property value, or nullptr. |
| [get_property(name, value)](#get_property-default) | Get a property value, or a default value. |
| [insert](#insert) | Insert a new property. |
| [remove](#remove) | Remove a property. |
| [reset](#reset) | Remove all properties. |
| [operator[]](#operator) | Get a property value, which must exist. |

<!-- ===================================================================== -->
---
#### <a id="constructor">pub::Properties::Properties();</a>

Creates an empty Properties object.

---
#### <a id="begin">MapIter_t pub::Properties::begin() const;</a>

Return value: An iterator for the first property, in name order.

---
#### <a id="end">MapIter_t pub::Properties::end() const;</a>

Return value: The end iterator.

---
#### <a id="get_property">virtual const char* pub::Properties::get_property(const string& name) const;</a>

Return value: The value of property `name`, or nullptr if there's no such
property.

---
#### <a id="get_property-default">virtual const char* pub::Properties::get_property(const string& name, const string& value) const;</a>

Return value: The value of property `name` or, if there's no such property,
`value.c_str()`.

__Note__ When `value` is returned, the result is only valid while `value`
exists. If `value` is a temporary, such as a string literal converted to
std::string, the result must be used within the same statement.

---
#### <a id="insert">virtual void pub::Properties::insert(const string& name, const string& value);</a>

Inserts property `name` with value `value`.

If the property already exists, pub::IndexException is thrown.

---
#### <a id="remove">virtual void pub::Properties::remove(const string& name);</a>

Removes property `name`.

If there's no such property, pub::IndexException is thrown.

---
#### <a id="reset">void pub::Properties::reset();</a>

Removes all properties.

---
#### <a id="operator">virtual const char* pub::Properties::operator[](const string& name) const;</a>

Return value: The value of property `name`.

If there's no such property, pub::IndexException is thrown.

<!-- ===================================================================== -->
#### Example

```cpp
#include <cstdio>
#include <pub/Properties.h>

int main() {
   pub::Properties props;
   props.insert("Color", "blue");
   props.insert("Size", "large");

   printf("color: %s\n", props["COLOR"]); // (Names are case insensitive)
   if( props.get_property("weight") == nullptr )
     printf("weight: (not set)\n");

   for(auto it= props.begin(); it != props.end(); ++it)
     printf("%s=%s\n", it->first.c_str(), it->second.c_str());
}
```

---
[Back](./REFERENCE.md)
