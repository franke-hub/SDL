//----------------------------------------------------------------------------
//
//       Copyright (c) 2026 Frank Eskesen.
//
//       This file is free content, distributed under the GNU General
//       Public License, version 3.0.
//       (See accompanying file LICENSE.GPL-3.0 or the original
//       contained within https://www.gnu.org/licenses/gpl-3.0.en.html)
//
// SPDX-License-Identifier: GPL-3.0-only
//-----------------------------------------------------------------------------
//
// Title-
//       check-crypto-policies.cpp
//
// Purpose-
//       Insure crypto policies are valid
//
// Last change date-
//       2026/12/13
//
//----------------------------------------------------------------------------
#include <string>                   // For std::string
#include <cstdlib>                  // For exit, ...
#include <cstring>                  // For strchr, ...

#include <sys/stat.h>               // For struct stat

#include <pub/config.h>             // For exported PUB macros
#include <pub/Data.h>               // For namespace pub::data
#include <pub/Debug.h>              // For namespace pub::debugging
#include <pub/List.h>               // For pub::List
#include <pub/utility.h>            // For pub::utility::to_string
#include <pub/utility.i>            // For Utility inline functions

#define PUB _PUB_NAMESPACE          // The PUB namespace
using namespace PUB::data;          // For pub::data objects
using namespace PUB::debugging;     // For debugf, ...
using PUB::DHDL_list;               // For (typedef) pub::DHDL_list
using PUB::List;                    // For (typedef) pub::List
using PUB::s2c;                     // String To const Char*
using std::string;                  // For (typedef) string

//----------------------------------------------------------------------------
// Constants for parameterization
//----------------------------------------------------------------------------
enum                                // Generic enum
{  HCDM= true                       // Hard Core Debug Mode?
,  VERBOSE= 1                       // Verbosity, higher is more verbose
}; // generic enum

//----------------------------------------------------------------------------
// Constants
//----------------------------------------------------------------------------
const char* path_name= "/etc/crypto-policies/back-ends";

const char* known_config[]=         // The known crypto configurators
{  "libssh.config"
,  "openssh.config"
,  "opensshserver.config"
,  nullptr
}; // known_configs

const char* known_cypher[]=         // The known cyphers
{  "ecdsa-sha2-nistp256"
,  "ecdsa-sha2-nistp256-cert-v01@openssh.com"
,  "ecdsa-sha2-nistp384"
,  "ecdsa-sha2-nistp384-cert-v01@openssh.com"
,  "ecdsa-sha2-nistp521"
,  "ecdsa-sha2-nistp521-cert-v01@openssh.com"
,  "sk-ecdsa-sha2-nistp256-cert-v01@openssh.com"
,  "sk-ecdsa-sha2-nistp256@openssh.com"
,  "sk-ssh-ed25519-cert-v01@openssh.com"
,  "sk-ssh-ed25519@openssh.com"
,  "ssh-ed25519"
,  "ssh-ed25519-cert-v01@openssh.com"
,  "ssh-mldsa44-ed25519"
,  "ssh-mldsa44-ed25519-cert"
,  "ssh-rsa"
,  "ssh-rsa-cert-v01@openssh.com"
,  nullptr
}; // known_cyphers

const char* known_type[]=           // The known cypher keys
{  "CASignatureAlgorithms"
,  "HostbasedAcceptedAlgorithms"
,  "HostKeyAlgorithms"
,  "PubkeyAcceptedAlgorithms"
,  "PubkeyAcceptedKeyTypes"
,  nullptr
}; // known_configs

//----------------------------------------------------------------------------
//
// Subroutine-
//       SNO
//
// Purpose-
//       Handle a Should Not Occur condition
//
//----------------------------------------------------------------------------
ATTRIB_PRINTF(1, 2)
static void
   SNO(const char* fmt, ...)        // Handle Should Not Occur condition
{
   va_list             argptr;      // Argument list pointer

   va_start(argptr, fmt);           // Initialize va_ functions
   verrorf(fmt, argptr);
   va_end(argptr);                  // Close va_ fuctions

   exit(1);
}

//----------------------------------------------------------------------------
//
// Subroutine-
//       check_policy
//
// Purpose-
//       Check a crypto policy file.
//
//----------------------------------------------------------------------------
static int                          // Error count
   check_policy(                    // Check policy
     const char*     file_name)     // With this file name
{
   Data  file(path_name, file_name); // Load the policy file
   List<Line>& list= (List<Line>&)file.line(); // Get the policy Line List
   Line* line= list.get_head();     // The current policy Line

   if( line == nullptr ) {          // If invalid file name
     debugf("check_policy file(%s) not found\n", s2c(file.full()));
     return 1;
   }
   debugf("\n\nFile(%s)\n", file_name);

   size_t lino= 1;                  // The current line number
   while( line ) {                  // Check cypher types
     const char* text= line->text;  // Get the line text
     tracef("%4d Line(%s)\n", __LINE__, text);

     const char*next= strchr(text, ' '); // Find the first (and only) blank
     if( next == nullptr )
       SNO("%4zd File(%s) '%s' No blank character found\n"
          , lino, file_name, text);
     string type(text, next-text);  // Cypher type

     bool found= false;
     for(int i= 0; known_type[i]; ++i) {
       if( type == known_type[i] ) {
         found= true;
         break;
       }
     }

     string out_line;               // The output line
     if( found ) {
       tracef("%4d Checking cypher type(%s)\n", __LINE__, s2c(type));
       out_line= type;              // Begin with cypher type
       out_line += " ";             // And blank delimiter
       text= next + 1;              // The list of comma-delimited cyphers

       bool first= true;            // TRUE for first cypher
       for(;;) {                    // For each cypher
         string cypher;
         next= strchr(text, ',');   // The end of the cypher name
         if( next ) {
           string temp(text, next-text);
           if( temp == "" )
             SNO("%4zd File(%s) '%s' Contains \",,\" sequence\n"
                , lino, file_name, line->text);
           cypher= temp;
         } else {
           cypher= text;
           if( cypher == "" )
             SNO("%4zd File(%s) '%s' Ends with a comma\n"
                , lino, file_name, line->text);
         }

         for(size_t i= 0; i<cypher.size(); ++i ) {
           if( cypher[i] == ' ' )
             SNO("%4zd File(%s) Cypher '%s'[%zd] is ' '\n"
                , lino, file_name, s2c(cypher), i);
         }

         found= false;
         for(int i= 0; known_cypher[i]; ++i) {
           if( cypher == known_cypher[i] ) {
             found= true;
             break;
           }
         }

         if( found ) {
           tracef("%4d Cypher(%s) OK\n", __LINE__, s2c(cypher));
           if( !first )
             out_line += ',';
           first= false;
           out_line += cypher;
         } else {
           tracef("%4zd Cypher(%s) NOT FOUND\n"
                 , lino, s2c(cypher));
         }

         if( HCDM )
           tracef("%4d text(%p) next(%p)\n", __LINE__, text, next);
         if( !next )
           break;

         text= next + 1;
       } // for(;;) // For each cypher
     } else {                       // If cypher type not found
       tracef("Skipping cypher type(%s)\n", s2c(type));
       out_line= line->text;
     } // if( found )

     if( out_line != line->text ) {
       debugf("%4d CHANGED:\n", __LINE__);
       debugf("inp_line '%s'\n", line->text);
       debugf("out_line '%s'\n", s2c(out_line));
     }

     debugf("%s\n", s2c(out_line));
     line= line->get_next();
     ++lino;
   } // while(line) // For each line

   return 0; // error count
}

//----------------------------------------------------------------------------
//
// Subroutine-
//       main
//
// Purpose-
//       Mainline code
//
//----------------------------------------------------------------------------
int                                 // Main return code
   main(int, char**)                // Mainline code
//   int             argc,          // Argument count
//   char*           argv[])        // Argument array
{
   //-------------------------------------------------------------------------
   // Process each config file
   //-------------------------------------------------------------------------
   for(int i= 0; known_config[i]; ++i)
     check_policy(known_config[i]);

   return 0;
}
