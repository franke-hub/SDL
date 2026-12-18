<!-- -------------------------------------------------------------------------
//
//       Copyright (c) 2024-2026 Frank Eskesen.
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
//       ~/doc/cpp/Utf.md
//
// Purpose-
//       Utf.h reference manual
//
// Last change date-
//       2026/11/06
//
-------------------------------------------------------------------------- -->
###### Defined in header <pub/Utf.h>
## pub::Utf

Utf.h provides UTF-8, UTF-16 and UTF-32 decoders and encoders.

Terminology:
- buffer: The (application-provided) storage area used for decoding and
encoding.
- column: A column is comprised of an initial (non-combining) Symbol plus
combining Symbols that follow it.
A column represents a glyph. Glyphs (for applications that support them)
require only a single display column.
(As a special case, the first Symbol is always treated as if a blank preceded
it.)
- decoder: The object used for accessing a const encoded buffer.
In addition to the decode method, methods are provided for positioning
within the buffer.
- encoder: The object used for encoding Symbols into a buffer.
- native unit: The machine storage unit used by a decoder or encoder.
- Symbol: A single UTF character (or "code point".)

Native units:
- The utf8_decoder and utf8_encoder use utf8_t native units.
Depending on a Symbol's value, 1, 2, 3, or 4 native units are needed to
represent it.
- The utf16_decoder and utf16_encoder use utf16_t native units.
Either 1 or 2 native units are needed to represent a Symbol.
- The utf32_decoder and utf32_encoder use utf32_t native units.
Each native unit represents a Symbol.

Usage notes:
- All objects are defined in namespace `pub`.
Including `<pub/Utf.i>` imports the Utf types, constants and static methods
into the default namespace.
(You generally shouldn't include Utf.i from a header file.)
- Neither decoders nor encoders allocate storage.
All storage areas are provided and managed by the application.
- A decoder never modifies its buffer, and the application must not modify
a buffer while a decoder is using it.
- An encoder's buffer address and length are set when it's constructed or
reset.
Buffer content and indexing are updated by encoding, copy, or assignment.
- When decoding or encoding, invalid encodings are silently replaced by
UNI_REPLACEMENT, the Unicode error replacement character.

Copy and assignment into a decoder:
- Assignment or copy into a target decoder from a source decoder or encoder
sets the target decoder's address and length from the source, and resets
the target decoder's position to the beginning of the buffer.
- No data is moved: the target decoder *shares* the source buffer.
After an encoder to decoder assignment, the encoder must not modify the
buffer area it shares with the decoder.
- The source must use the same UTF type as the target decoder.

Copy and assignment into an encoder:
- Assignment or copy into a target encoder from a source encoder or decoder
is always a copy operation:
  - The target encoder is reset (its column and offset are set to zero.)
  - Symbols are decoded from (a decoder copy of) the source and encoded
into the target encoder, one by one. The source is never modified.
  - If a Symbol doesn't fit in the target buffer, encoding stops and
pub::utf_overflow_error is thrown.
- A Byte Order Mark is never copied into a utf8_encoder.

** <a id="Utf_classes">Utf Classes</a> **
| Class             | Description
| :---------------- | :--------------------------------------------------- |
| [Utf](#Utf) | The base for all decoders and encoders: types, constants, and static methods |
| [utf8_decoder](#utf8_decoder) | The UTF-8 decoder |
| [utf16_decoder](#utf16_decoder) | The UTF-16 decoder |
| [utf32_decoder](#utf32_decoder) | The UTF-32 decoder |
| [utf8_encoder](#utf8_encoder) | The UTF-8 encoder |
| [utf16_encoder](#utf16_encoder) | The UTF-16 encoder |
| [utf32_encoder](#utf32_encoder) | The UTF-32 encoder |
| [utf_invalid_argument](#exceptions) | Exception: an argument was rejected |
| [utf_overflow_error](#exceptions) | Exception: an encoder buffer is too small |

<!-- ===================================================================== -->
#### <a id="Utf">pub::Utf</a>

Types:
```
typedef uint8_t        utf8_t;      // The UTF-8    native unit type
typedef uint16_t       utf16_t;     // The UTF-16   native unit type
typedef uint16_t       utf16BE_t;   // The UTF-16BE native unit type
typedef uint16_t       utf16LE_t;   // The UTF-16LE native unit type
typedef uint32_t       utf32_t;     // The UTF-32   native unit type
typedef uint32_t       utf32BE_t;   // The UTF-32BE native unit type
typedef uint32_t       utf32LE_t;   // The UTF-32LE native unit type

typedef size_t         Count;       // A Symbol or column count
typedef size_t         Index;       // A Symbol or column index
typedef size_t         Length;      // Length in native units
typedef size_t         Offset;      // Offset/index in native units
typedef utf32_t        Symbol;      // A UTF Symbol (code point)
```

Constants:
```
enum                                // Unicode characters
{  BYTE_ORDER_MARK=    0x0000'FEFF  // Big endian Byte Order Mark, a.k.a BOM
,  MARK_ORDER_BYTE=    0x0000'FFFE  // Little endian Byte Order Mark
,  BYTE_ORDER_MARK32=  0x0000'FEFF  // 32-bit big endian Byte Order Mark
,  MARK_ORDER_BYTE32=  0xFFFE'0000  // 32-bit little endian Byte Order Mark
,  UNI_REPLACEMENT=    0x0000'FFFD  // Unicode error replacement character
};

enum MODE                           // Decoding/encoding mode
{  MODE_RESET= 0                    // Mode undefined, big endian assumed
,  MODE_BE                          // Big endian mode
,  MODE_LE                          // Little endian mode
};

static const Symbol    UTF_EOF;     // decode: No Symbols remain
```

Static methods:
- `static bool is_combining(Symbol code);` TRUE iff `code` is a combining
character.
- `static bool is_unicode(Symbol code);` TRUE iff `code` is within the
Unicode range.
- `static Length utflen(const utf8_t* addr);` (also utf16_t and utf32_t)
The length, in native units, of a zero-terminated string.

<!-- ===================================================================== -->
#### <a id="exceptions">Exceptions</a>

- `pub::utf_invalid_argument` (a std::invalid_argument):
Thrown when an argument is rejected.
- `pub::utf_overflow_error` (a std::overflow_error):
Thrown by an assignment operation when the target encoder's buffer cannot
contain all of the source.

<!-- ===================================================================== -->
#### <a id="utf8_decoder">[utf8_decoder](./pub_utf-decoder08.md#header)</a>
| Method | Purpose |
|--------|---------|
| [attributes](./pub_utf-decoder08.md#attrib) | Decoder attributes. |
| [constructor](./pub_utf-decoder08.md#constr) | Decoder constructors. |
| [assignment](./pub_utf-decoder08.md#assign) | Assignment operators. |
| [debug](./pub_utf-decoder08.md#debugd) | Debugging display. |
| [get_column_count](./pub_utf-decoder08.md#get-cc) | Get the total column count. |
| [get_column_index](./pub_utf-decoder08.md#get-ci) | Get the current column index. |
| [get_length](./pub_utf-decoder08.md#get-ln) | Get the decoder buffer length. |
| [get_offset](./pub_utf-decoder08.md#get-of) | Get the current offset. |
| [get_symbol_count](./pub_utf-decoder08.md#get-sc) | Get the total symbol count. |
| [is_combining](./pub_utf-decoder08.md#iscomb) | Test for combining Symbol. |
| [set_column_index](./pub_utf-decoder08.md#set-ci) | Set the current column index. |
| [set_symbol_index](./pub_utf-decoder08.md#set-si) | Set the current Symbol index. |
| [copy_column](./pub_utf-decoder08.md#copycc) | Copy the current column. |
| [current](./pub_utf-decoder08.md#curent) | Get the current Symbol. |
| [decode](./pub_utf-decoder08.md#decode) | Decode the current Symbol. |
| [reset](./pub_utf-decoder08.md#resets) | Reset the decoder. |

<!-- ===================================================================== -->
#### <a id="utf16_decoder">[utf16_decoder](./pub_utf-decoder16.md#header)</a>
| Method | Purpose |
|--------|---------|
| [attributes](./pub_utf-decoder16.md#attrib) | Decoder attributes. |
| [constructor](./pub_utf-decoder16.md#constr) | Decoder constructors. |
| [assignment](./pub_utf-decoder16.md#assign) | Assignment operators. |
| [debug](./pub_utf-decoder16.md#debugd) | Debugging display. |
| [get_column_count](./pub_utf-decoder16.md#get-cc) | Get the total column count. |
| [get_column_index](./pub_utf-decoder16.md#get-ci) | Get the current column index. |
| [get_length](./pub_utf-decoder16.md#get-ln) | Get the decoder buffer length. |
| [get_mode](./pub_utf-decoder16.md#get-md) | Get the decoder MODE. |
| [get_offset](./pub_utf-decoder16.md#get-of) | Get the current offset. |
| [get_origin](./pub_utf-decoder16.md#get-or) | Get the first data Symbol offset. |
| [get_symbol_count](./pub_utf-decoder16.md#get-sc) | Get the total symbol count. |
| [is_combining](./pub_utf-decoder16.md#iscomb) | Test for combining Symbol. |
| [set_column_index](./pub_utf-decoder16.md#set-ci) | Set the current column index. |
| [set_mode](./pub_utf-decoder16.md#set-md) | Set the decoder MODE. |
| [set_symbol_index](./pub_utf-decoder16.md#set-si) | Set the current Symbol index. |
| [copy_column](./pub_utf-decoder16.md#copycc) | Copy the current column. |
| [current](./pub_utf-decoder16.md#curent) | Get the current Symbol. |
| [decode](./pub_utf-decoder16.md#decode) | Decode the current Symbol. |
| [reset](./pub_utf-decoder16.md#resets) | Reset the decoder. |

<!-- ===================================================================== -->
#### <a id="utf32_decoder">[utf32_decoder](./pub_utf-decoder32.md#header)</a>
| Method | Purpose |
|--------|---------|
| [attributes](./pub_utf-decoder32.md#attrib) | Decoder attributes. |
| [constructor](./pub_utf-decoder32.md#constr) | Decoder constructors. |
| [assignment](./pub_utf-decoder32.md#assign) | Assignment operators. |
| [debug](./pub_utf-decoder32.md#debugd) | Debugging display. |
| [get_column_count](./pub_utf-decoder32.md#get-cc) | Get the total column count. |
| [get_column_index](./pub_utf-decoder32.md#get-ci) | Get the current column index. |
| [get_length](./pub_utf-decoder32.md#get-ln) | Get the decoder buffer length. |
| [get_mode](./pub_utf-decoder32.md#get-md) | Get the decoder MODE. |
| [get_offset](./pub_utf-decoder32.md#get-of) | Get the current offset. |
| [get_origin](./pub_utf-decoder32.md#get-or) | Get the first data Symbol offset. |
| [get_symbol_count](./pub_utf-decoder32.md#get-sc) | Get the total symbol count. |
| [is_combining](./pub_utf-decoder32.md#iscomb) | Test for combining Symbol. |
| [set_column_index](./pub_utf-decoder32.md#set-ci) | Set the current column index. |
| [set_mode](./pub_utf-decoder32.md#set-md) | Set the decoder MODE. |
| [set_symbol_index](./pub_utf-decoder32.md#set-si) | Set the current Symbol index. |
| [copy_column](./pub_utf-decoder32.md#copycc) | Copy the current column. |
| [current](./pub_utf-decoder32.md#curent) | Get the current Symbol. |
| [decode](./pub_utf-decoder32.md#decode) | Decode the current Symbol. |
| [reset](./pub_utf-decoder32.md#resets) | Reset the decoder. |

<!-- ===================================================================== -->
#### <a id="utf8_encoder">[utf8_encoder](./pub_utf-encoder08.md#header)</a>
| Method | Purpose |
|--------|---------|
| [attributes](./pub_utf-encoder08.md#attrib) | Encoder attributes. |
| [constructor](./pub_utf-encoder08.md#constr) | Encoder constructors. |
| [assignment](./pub_utf-encoder08.md#assign) | Assignment operators. |
| [debug](./pub_utf-encoder08.md#debugd) | Debugging display. |
| [get_column_index](./pub_utf-encoder08.md#get-ci) | Get the current column index. |
| [get_offset](./pub_utf-encoder08.md#get-of) | Get the current offset. |
| [encode](./pub_utf-encoder08.md#encode) | Encode a Symbol. |
| [reset](./pub_utf-encoder08.md#resets) | Reset the encoder. |

<!-- ===================================================================== -->
#### <a id="utf16_encoder">[utf16_encoder](./pub_utf-encoder16.md#header)</a>
| Method | Purpose |
|--------|---------|
| [attributes](./pub_utf-encoder16.md#attrib) | Encoder attributes. |
| [constructor](./pub_utf-encoder16.md#constr) | Encoder constructors. |
| [assignment](./pub_utf-encoder16.md#assign) | Assignment operators. |
| [debug](./pub_utf-encoder16.md#debugd) | Debugging display. |
| [get_column_index](./pub_utf-encoder16.md#get-ci) | Get the current column index. |
| [get_mode](./pub_utf-encoder16.md#get-md) | Get the encoder MODE. |
| [get_offset](./pub_utf-encoder16.md#get-of) | Get the current offset. |
| [set_mode](./pub_utf-encoder16.md#set-md) | Set the encoder MODE. |
| [encode](./pub_utf-encoder16.md#encode) | Encode a Symbol. |
| [reset](./pub_utf-encoder16.md#resets) | Reset the encoder. |

<!-- ===================================================================== -->
#### <a id="utf32_encoder">[utf32_encoder](./pub_utf-encoder32.md#header)</a>
| Method | Purpose |
|--------|---------|
| [attributes](./pub_utf-encoder32.md#attrib) | Encoder attributes. |
| [constructor](./pub_utf-encoder32.md#constr) | Encoder constructors. |
| [assignment](./pub_utf-encoder32.md#assign) | Assignment operators. |
| [debug](./pub_utf-encoder32.md#debugd) | Debugging display. |
| [get_column_index](./pub_utf-encoder32.md#get-ci) | Get the current column index. |
| [get_mode](./pub_utf-encoder32.md#get-md) | Get the encoder MODE. |
| [get_offset](./pub_utf-encoder32.md#get-of) | Get the current offset. |
| [set_mode](./pub_utf-encoder32.md#set-md) | Set the encoder MODE. |
| [encode](./pub_utf-encoder32.md#encode) | Encode a Symbol. |
| [reset](./pub_utf-encoder32.md#resets) | Reset the encoder. |

<!-- ===================================================================== -->
#### Example
This example converts UTF-8 strings into UTF-16 strings, reading each UTF-8
string from stdin and writing the UTF-16 to stdout.

```cpp
#include <cstdio>                   // For EOF
#include <exception>                // For std::runtime_error
#include "pub/Utf.i"                // Import Utf.h symbols into namespace

enum { DIM= 512 };                  // Input/output buffer size

static void output(                 // Convert and output UTF-8 string
   const char*         text,        // The UTF-8 string
   int                 size)        // Of this BYTE length
{
   utf16_t             out[DIM];    // UTF-16 output buffer
   utf16_encoder       encoder(out, DIM, MODE_BE);

   encoder= utf8_decoder(text, size);
   if( encoder.encode('\n') == 0 )
     throw pub::utf_overflow_error("Output buffer too small");

   int M= (int)(encoder.get_offset() * sizeof(utf16_t));
   for(int i= 0; i < M; ++i) {
     int C= putchar(((char*)out)[i]);
     if( C < 0 )                    // If error (not (unsigned char)text[i])
       throw std::runtime_error("putchar EOF");
   }
}

int main() {
   char                inp[DIM];    // UTF-8 input buffer

   putchar(0xFE);                   // Write big-endian Byte Order Mark
   putchar(0xFF);                   // "

   for(;;) {                        // Read and convert lines
     for(int inp_ix= 0; ;) {
       int C= getchar();
       if( C == EOF ) {
         if( inp_ix )
           output(inp, inp_ix);
         return 0;
       }

       if( C == '\r' )              // Ignore '\r'
         continue;
       if( C == '\n' ) {            // If end of line
         output(inp, inp_ix);
         break;
       }

       if( inp_ix >= DIM )
         throw pub::utf_overflow_error("Input buffer too small");
       inp[inp_ix++]= C;
     }
   }
}
```

---
[Back](./REFERENCE.md)
