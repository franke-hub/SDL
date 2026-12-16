//----------------------------------------------------------------------------
//
//       Copyright (c) 2020-2026 Frank Eskesen.
//
//       This file is free content, distributed under the Lesser GNU
//       General Public License, version 3.0.
//       (See accompanying file LICENSE.LGPL-3.0 or the original
//       contained within https://www.gnu.org/licenses/lgpl-3.0.en.html)
//
// SPDX-License-Identifier: LGPL-3.0-only
//----------------------------------------------------------------------------
//
// Title-
//       Parser.h
//
// Purpose-
//       Simple parameter file parser.
//
// Last change date-
//       2026/12/15
//
// Notes-
//       An parameter file consists of section name declarations:
//         [section name]                       {; comment to end of line}
//
//       and parameter name/value declarations:
//         parameter name {= {parameter value}} {; comment to end of line}
//
//       (The default parameter value is "")
//       Leading and trailing blanks are removed from both the parameter
//       name and value. Quotations allow special characters (including
//       leading and trailing blanks) in the name or value.
//
//       Spaces are significant in section names.
//
//       Comment lines begin with semicolons.
//
//----------------------------------------------------------------------------
#ifndef _LIBPUB_PARSER_H_INCLUDED
#define _LIBPUB_PARSER_H_INCLUDED

#include <string>                   // For std::string

#include "pub/List.h"               // For pub::List

_LIBPUB_BEGIN_NAMESPACE_VISIBILITY(default)
//----------------------------------------------------------------------------
//
// Class-
//       Parser
//
// Purpose-
//       External Parameter controls.
//
//----------------------------------------------------------------------------
class Parser {
//----------------------------------------------------------------------------
// Parser::Structures
//----------------------------------------------------------------------------
protected:
struct Parameter : public List<Parameter>::Link {
std::string            parm_name;   // The Parameter's name
std::string            parm_value;  // The Parameter's value
};

struct Section : public List<Section>::Link {
std::string            sect_name;   // This Section's name
List<Parameter>        parm_list;   // The Parameter list
};

//----------------------------------------------------------------------------
// Parser::Attributes
//----------------------------------------------------------------------------
protected:
long                   error_count; // Parse error count
std::string            file_name;   // The file name
List<Section>          sect_list;   // The Section List

//----------------------------------------------------------------------------
// Parser::Constructors/Destructor
//----------------------------------------------------------------------------
public:
   Parser(                          // Default constructor
     const char*       file_name= nullptr) // File name
{  open(file_name); }

   Parser(                          // Default constructor
     std::string       file_name)   // File name string
{  open(file_name); }

   ~Parser( void )                  // Destructor
{  close(); }

void
   debug( void ) const;             // Debugging display

//----------------------------------------------------------------------------
// Internal methods
//----------------------------------------------------------------------------
protected:
void
   error(                           // Handle error
     size_t            line,        // Caller's line number
     const char*       mess);       // Error message

const Parameter*                    // The updated Parameter
   update(                          // Update or insert parameter
     Section*          sect,        // For this section
     std::string       parm_name,   // And this parameter name
     std::string       parm_value); // And this parameter value

//----------------------------------------------------------------------------
//
// Method-
//       Parser::open
//
// Purpose-
//       (Re)load the parameter file
//
// Return code values-
//       =0 Successful, no parsing errors.
//       >0 Parse error count (Error messages written to stderr)
//
// Implementation notes-
//       A nullptr file_name resets the Parser and always returns 0.
//
//----------------------------------------------------------------------------
public:
long                                // Return code, error_count
   open(                            // Open the parameter file
     const char*       file_name= nullptr); // The parameter file name

long                                // Return code, error_count
   open(                            // Open the parameter file
     std::string       file_name)   // The parameter file name
{  return open(file_name.c_str()); }

//----------------------------------------------------------------------------
//
// Method-
//       Parser::close
//
// Purpose-
//       Reset the Parser.
//
//----------------------------------------------------------------------------
void
   close( void );                   // Close the parameter file

//----------------------------------------------------------------------------
//
// Method-
//       Parser::get_next
//
// Purpose-
//       Get next section or parameter name (for iteration.)
//
// Implementation notes-
//       Users MUST NOT modify (or free) the returned value.
//
//----------------------------------------------------------------------------
const char*                         // The next section name
   get_next(                        // Get the next section name
     const char*       sect) const; // The current section name

const char*                         // The next parameter name
   get_next(                        // Get the next parameter name
     const char*       sect,        // The current section name
     const char*       parm) const; // The current parameter name

//----------------------------------------------------------------------------
//
// Method-
//       Parser::get_value
//
// Purpose-
//       Extract a parameter value.
//
// Implementation notes-
//       Users MUST NOT modify (or free) the returned parameter value.
//
//----------------------------------------------------------------------------
const char*                         // The parameter value
   get_value(                       // Get parameter value
     const char*       sect,        // The section name (nullptr allowed)
     const char*       parm) const; // The parameter name

const char*                         // The parameter value
   get_value(                       // Get parameter value
     std::string       sect,        // The section name
     std::string       parm) const  // The parameter name
{  return get_value(sect.c_str(), parm.c_str()); }

//----------------------------------------------------------------------------
//
// Method-
//       Parser::locate(const char*)
//       Parser::locate(Section*, const char*)
//       Parser::locate(const char*, const char*)
//
// Purpose-
//       Locate a Section.
//       Locate a Parameter.
//       Locate a Parameter.
//
//----------------------------------------------------------------------------
Section*                            // The associated Section
   locate(                          // Locate Section
     const char*       sect_name);  // For this section name

Parameter*                          // The associated Parameter
   locate(                          // Locate Parameter
     const Section*    section,     // For this Section
     const std::string parm_name);  // And this parameter name

Parameter*                          // The Parameter
   locate(                          // Locate Parameter
     const char*       sect_name,   // For this section name
     const char*       parm_name)   // And this parameter name
{  return locate(locate(sect_name), parm_name); }
}; // class Parser
_LIBPUB_END_NAMESPACE
#endif // LIBPUB_PARSER_H_INCLUDED
