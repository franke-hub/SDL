//----------------------------------------------------------------------------
//
//       Copyright (c) 2018-2026 Frank Eskesen.
//
//       This file is free content, distributed under the GNU General
//       Public License, version 3.0.
//       (See accompanying file LICENSE.GPL-3.0 or the original
//       contained within https://www.gnu.org/licenses/gpl-3.0.en.html)
//
// SPDX-License-Identifier: GPL-3.0-only
//----------------------------------------------------------------------------
//
// Title-
//       Quick.cpp
//
// Purpose-
//       Quick verification tests.
//
// Last change date-
//       2026/12/15
//
//----------------------------------------------------------------------------
#include <iostream>                 // For std::cout
#include <string>                   // For std::string
#include <thread>                   // For std::thread, std::thread::id
#include <cctype>                   // For isprint()
#include <cerrno>                   // For errno, ...
#include <climits>                  // For INT_MIN, INT_MAX, ...
#include <cstddef>                  // For offsetof
#include <cstdlib>                  // For getenv

#include "pub/TEST.H"               // For error counting
#include "pub/Debug.h"              // For namespace pub::debugging
#include "pub/diag-pristine.h"      // For namespace pub::debugging
#include "pub/Dictionary.h"         // For pub::Dictionary
#include "pub/Exception.h"          // For pub::Exception
#include "pub/Latch.h"              // See test_Latch
#include "pub/mutex.h"              // See test_mutex
#include "pub/Named.h"              // For pub::Named
#include "pub/Reporter.h"           // For pub::Reporter
#include "pub/Signals.h"            // See test_Signals
#include "pub/Statistic.h"          // For pub::Statistic
#include "pub/System.h"             // For pub::System::debug test
#include "pub/Thread.h"             // For pub::Thread
#include "pub/Trace.h"              // See test_Trace
#include "pub/utility.h"            // For pub::utility
#include "pub/Wrapper.h"            // For pub::Wrapper

#define PUB _LIBPUB_NAMESPACE
using namespace PUB;
using namespace PUB::debugging;
using PUB::diag::Pristine;
using PUB::utility::dump;
using PUB::Wrapper;

using std::cout;
using std::string;

//----------------------------------------------------------------------------
// Constants for parameterization
//----------------------------------------------------------------------------
enum                                // Generic enum
{  HCDM= false                      // Hard Core Debug Mode?
,  VERBOSITY= 0                     // VERBOSITY, higher is more verbose
}; // Generic enum

// Reverse the #define and #undef statements to change the selection
#ifndef TEST_COMPILE_ERRORS         // Test compilation errors?
#define TEST_COMPILE_ERRORS true    // Test compilation errors
#undef  TEST_COMPILE_ERRORS         // Don't test compilation errors
#endif

//----------------------------------------------------------------------------
// Constants
//----------------------------------------------------------------------------
static constexpr const uintptr_t HBIT= XCL_latch::HBIT;
static constexpr const uintptr_t HONE= XCL_latch::HONE;

//----------------------------------------------------------------------------
// Options
//----------------------------------------------------------------------------
static int             opt_TEST= false; // (Only set if --all)
static int             opt_case= false; // (Only set if --all)
static int             opt_dict= false; // (Only set if --all)
static int             opt_diag= false; // (Only set if --all)
static int             opt_dump= false; // --dump
static int             opt_latch= false; // --latch
static int             opt_misc= false; // --misc
static int             opt_mutex= false; // --mutex
static int             opt_report= false; // --report
static int             opt_signals= false; // --signals
//     int             opt_string= false; // (Only set if --all)
static int             opt_trace= false; // --trace

static struct option   opts[]=      // Options
{  {"all",     optional_argument, nullptr,         0}
,  {"dump",    no_argument,       &opt_dump,    true}
,  {"latch",   no_argument,       &opt_latch,   true}
,  {"misc",    no_argument,       &opt_misc,    true}
,  {"mutex",   no_argument,       &opt_mutex,   true}
,  {"report",  no_argument,       &opt_report,  true}
,  {"signals", no_argument,       &opt_signals, true}
,  {"trace",   no_argument,       &opt_trace,   true}
,  {0, 0, 0, 0}                     // (End of option list)
};

//----------------------------------------------------------------------------
//
// Struct-
//       SampleRecord
//
// Purpose-
//       Sample record, for pub::Reporter test
//
// Implementation notes-
//        Compiler restriction: an object that defines an operator() function
//        must be copyable. If a subclass has an operator() function, that
//        function cannot be invoked using a superclass name unless that
//        superclass is copyable.
//
//        If we tried to use SampleRecord() to invoke pub::Reporter::Record(),
//        SampleRecord would need to have a copy constructor.
//
//        In order to define a SampleRecord::operator() function, SampleRecord
//        would need to be copy constructable whether or not the function is
//        used.
//
//----------------------------------------------------------------------------
struct SampleRecord : public pub::Reporter::Record {
pub::statistic::Active stat;        // A named, reported statistic

   SampleRecord(std::string name= "unnamed")
:  Record()
{
   this->name= name;

   on_report([this]() {
//   printf("on_report(%s)\n", this->name.c_str());
     char buffer[128];              // (More than large enough)
     sprintf(buffer, "{%8zd,%8zd,%8zd,%8zd}: "
            , stat.counter.load(), stat.current.load()
            , stat.maximum.load(), stat.minimum.load());
     return std::string(buffer) + this->name;
   }); // on_report

   on_reset([this]() {
     printf("on_reset(%s)\n", this->name.c_str());
     stat.counter.store(0);
     stat.current.store(0);
     stat.maximum.store(0);
     stat.minimum.store(0);
   }); // on_reset
}  // (constructor)

// The stat field cannot be simply copied, but we don't have to actually copy
// it in our copy constructor.
   SampleRecord(const SampleRecord&) {}

void operator()(pub::Reporter::Record& R) {
   std::cout << "sample " << R.h_report() << "\n";
}; // operator()
}; // struct SampleRecord

struct SampleReport {
void operator()(pub::Reporter::Record& R) {
   std::cout << "struct " << R.h_report() << "\n";
}; // operator()
}; // SampleReport

//----------------------------------------------------------------------------
//
// Subroutine-
//       verbosely
//
// Purpose-
//       If opt_verbose specified, print line number
//
//----------------------------------------------------------------------------
static inline void
   verbosely(int line)
{  if( opt_verbose ) debugf("%4d Quick\n", line); }

//----------------------------------------------------------------------------
//
// Subroutine-
//       test_case
//
// Purpose-
//       Testcase example
//
//----------------------------------------------------------------------------
static inline int
   test_case( void )
{
   if( opt_verbose )
     debugf("\ntest_case\n");

   int error_count= 0;              // Error counter

   error_count += VERIFY( true );   // Dummy test

   return error_count;
}

//----------------------------------------------------------------------------
//
// Subroutine-
//       test_diag
//
// Purpose-
//       Test diagnostic diag-pristine.h
//
//----------------------------------------------------------------------------
#pragma GCC diagnostic ignored "-Warray-bounds"
static void
   test_diag_error(void* V)         // Deliberately trash of before and after
{
   char* C= (char*)V;
   *(C -  1)= 0xff;
   *(C + 32)= 0xff;
}
#pragma GCC diagnostic pop

static inline int
   test_diag( void )
{
   if( opt_verbose )
     debugf("\ntest_diag\n");

   struct {
     Pristine before;
     char buffer[32]= {};
     Pristine after;
   } S;

   int error_count= 0;              // Error counter

   if( opt_verbose ) {
     void* V= S.buffer;
     test_diag_error(V);
     debugf("Two error messages expected...\n");
     Pristine::opt_hcdm= true;
   }

   return error_count;
}

//----------------------------------------------------------------------------
//
// Subroutine-
//       test_dict
//
// Purpose-
//       Test Dictionary.h
//
//----------------------------------------------------------------------------
static inline int
   test_dict( void )
{
   if( opt_verbose )
     debugf("\ntest_dict\n");

   using PUB::Dictionary;

   int error_count= 0;              // Error counter

   const char* home= getenv("HOME");
   error_count += VERIFY( home != nullptr );
   if( error_count )
     return error_count;

   static const char* dict_init[3]=
   {  "/Library/*INVALID_PATH*/local.dic"
   ,  "/Library/Spelling/local.dic"
   ,  nullptr
   };

   char* dict_list[3]=
   {  nullptr
   ,  nullptr
   ,  nullptr
   };

   {{{{
     std::string name(home);
     name += dict_init[0];
     dict_list[0]= strdup(name.c_str());
     error_count += VERIFY( dict_list[0] != nullptr );
     if( error_count )
       return error_count;
   }}}}

   {{{{
     std::string name(home);
     name += dict_init[1];
     dict_list[1]= strdup(name.c_str());
     error_count += VERIFY( dict_list[1] != nullptr );
     if( error_count )
       return error_count;
   }}}}

   if( opt_verbose ) {
     Dictionary dict((const char**)dict_list); // Compilation/Load test
     dict.debug("Usage test", opt_verbose);

     if( opt_verbose > 5) {
       debugf("Full dictionary\n");
       size_t i= 0;
       for(auto iter= dict.begin(); iter != dict.end(); ++iter) {
         debugf("[%6zd] '%s'\n", i++, iter->word.c_str());
       }
     }
   } else {
     Dictionary dict;               // Compilation/Load test
   }

   free(dict_list[0]);
   free(dict_list[1]);

   error_count += VERIFY( true );   // Dummy test

   return error_count;
}

//----------------------------------------------------------------------------
//
// Subroutine-
//       test_dump
//
// Purpose-
//       Test utility::dump.h
//
//----------------------------------------------------------------------------
static inline void
   test_dump(                       // Test utility::dump.h
     const char*       buffer,      // The test buffer
     unsigned int      origin,      // The dump origin
     unsigned int      length,      // The dump length
     unsigned int      offset)      // The (virtual) origin
{
   using PUB::utility::dump;

   char* ORIGIN= nullptr;
   ORIGIN += offset;

   FILE* stdbug= Debug::get()->get_FILE();
   fprintf(stdbug, "\n%p[%.2x:%.4x:%.2x]\n", buffer, origin, length, offset);
   dump(stdbug, buffer + origin, length, ORIGIN);

   if( opt_verbose ) {
     fprintf(stdout, "\n%p[%.2x:%.4x:%.2x]\n", buffer, origin, length, offset);
     dump(stdout, buffer + origin, length, ORIGIN);
   }
}

static inline void
   test_dump(                       // Test utility::dump.h
     const char*       buffer,      // The test buffer
     unsigned int      origin,      // The dump origin
     unsigned int      length)      // The dump length
{
   using PUB::utility::dump;

   FILE* stdbug= Debug::get()->get_FILE();
   fprintf(stdbug, "\n%p[%.2x:%.4x]\n", buffer, origin, length);
   dump(buffer + origin, length);

   if( opt_verbose ) {
     fprintf(stdout, "\n%p[%.2x:%.4x]\n", buffer, origin, length);
     dump(stdout, buffer + origin, length);
   }
}


static inline int
   test_dump( void )                // Test utility::dump
{
   if( opt_verbose )
     debugf("\ntest_dump (See: debug.out)");

   int                 error_count= 0; // Number of errors encountered

   using PUB::utility::dump;
   alignas(256) char buffer[256];
   for(int i=  0; i<32; i++)
     buffer[i]= i;
   for(size_t i= 32; i<sizeof(buffer); i++)
     buffer[i]= "0123456789ABCDEF"[i%16];

   test_dump(buffer,  3,   3);
   test_dump(buffer,  3,  29);
   test_dump(buffer, 14,  14);
   test_dump(buffer,  1, 126);
   test_dump(buffer, 33, 126);
   test_dump(buffer,  0, 128);
   test_dump(buffer,  1, 128);

   test_dump(buffer,  3,   3,  3);
   test_dump(buffer,  3,  29,  3);
   test_dump(buffer, 14,  14, 14);
   test_dump(buffer,  1, 126,  1);
   test_dump(buffer,  0, 128,  0);
   test_dump(buffer,  1, 128,  1);

   test_dump(buffer,  0, 256);

   return error_count;
}

//----------------------------------------------------------------------------
//
// Subroutine-
//       test_Latch
//
// Purpose-
//       (Minimally) test Latch.h
//
//----------------------------------------------------------------------------
static inline int
   test_Latch( void )               // Test Latch.h
{
   if( opt_verbose )
     debugf("\ntest_Latch\n");

   int                 error_count= 0; // Number of errors encountered

   std::thread::id null_id= std::thread::id();
   std::thread::id tid;             // The current recursive.latch.load()

   //-------------------------------------------------------------------------
   if( opt_verbose )
     debugf("..Testing: Latch\n");
   Latch latch;

   error_count += MUST_EQ(false, latch.is_held());
   latch.lock();
   error_count += MUST_EQ(true,  latch.is_held());
   latch.unlock();
   error_count += MUST_EQ(false, latch.is_held());

   error_count += MUST_EQ(true,  latch.try_lock());
   error_count += MUST_EQ(true,  latch.is_held());
   latch.unlock();
   error_count += MUST_EQ(false, latch.is_held());

   try {                            // Test unlock when not held
     latch.unlock();
     error_count += MUST_NOT(Fail to throw an exception);
   } catch(std::runtime_error& X) {
     if( opt_verbose )
       debugf("%4d ..As expected: %s\n", __LINE__, X.what());
   }

   //-------------------------------------------------------------------------
   if( opt_verbose )
     debugf("..Testing: RecursiveLatch\n");
   RecursiveLatch recursive;

   error_count += MUST_EQ(false, recursive.is_held());
   tid= recursive.owner.load();
   error_count += MUST_EQ(tid, null_id);
   error_count += MUST_EQ(recursive.count, 0);

   {{{{ std::lock_guard<decltype(recursive)> lock1(recursive);
     error_count += MUST_EQ(true,  recursive.is_held());
     error_count += MUST_EQ(recursive.count, 1);

     {{{{ std::lock_guard<decltype(recursive)> lock2(recursive);
       error_count += MUST_EQ(true,  recursive.is_held());
       error_count += MUST_EQ(recursive.count, 2);
     }}}}

     error_count += MUST_EQ(recursive.count, 1);
     error_count += MUST_EQ(true,  recursive.is_held());
   }}}}
   error_count += MUST_EQ(false, recursive.is_held());
   tid= recursive.owner.load();
   error_count += MUST_EQ(tid, null_id);
   error_count += MUST_EQ(recursive.count, 0);

   try {                            // Test unlock when not held
     recursive.unlock();
     error_count += MUST_NOT(Fail to throw an exception);
   } catch(std::runtime_error& X) {
     if( opt_verbose )
       debugf("%4d ..As expected: %s\n", __LINE__, X.what());
   }

   //-------------------------------------------------------------------------
   if( opt_verbose )
     debugf("..Testing: SHR/XCL_latch\n");
   SHR_latch shr;
   XCL_latch xcl(shr);
   error_count += MUST_EQ(false, shr.is_held());
   error_count += MUST_EQ(false, xcl.is_held());

   //- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
   // Test multiple SHR_latch::lock
   xcl.reset();                     // (Reset: No latch held)
   {{{{ std::lock_guard<decltype(shr)> lock1(shr);
     error_count += MUST_EQ(shr.count.load(), 1);
     error_count += MUST_EQ(true,  shr.is_held());
     error_count += MUST_EQ(false, xcl.is_held());

     // At this point xcl.try_lock() will livelock waiting for shr.unlock()
//   if( xcl.try_lock() )
//     error_count += MUST_NOT(Obtain exclusive while shared);

     {{{{ std::lock_guard<decltype(shr)> lock2(shr);
       error_count += MUST_EQ(shr.count, 2);
     }}}}
     error_count += MUST_EQ(shr.count, 1);
   }}}}
   error_count += MUST_EQ(shr.count, 0);
   error_count += MUST_EQ(false, shr.is_held());
   error_count += MUST_EQ(false, xcl.is_held());

   //- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
   // Test XCL unlock from try_lock // Same as lock_guard lock(xcl)
   xcl.reset();                     // (Reset: No latch held)
   if( xcl.try_lock() )
   {
     error_count += MUST_EQ(true,  shr.is_held());
     error_count += MUST_EQ(true,  xcl.is_held());
     error_count += MUST_EQ(shr.count, HBIT);
     xcl.unlock();
     error_count += MUST_EQ(shr.count, 0);
   } else {
     error_count += MUST_NOT(Fail to obtain exclusive latch);
   }
   error_count += MUST_EQ(false, shr.is_held());
   error_count += MUST_EQ(false, xcl.is_held());

   //- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
   // Test XCL lock_guard
   {{{{ std::lock_guard<decltype(xcl)> lock(xcl);
     error_count += MUST_EQ(shr.count, HBIT);
     error_count += MUST_EQ(true,  shr.is_held());
     error_count += MUST_EQ(true,  xcl.is_held());
   }}}}
   error_count += MUST_EQ(shr.count, 0);
   error_count += MUST_EQ(shr.owner, null_id);
   error_count += MUST_EQ(false, shr.is_held());
   error_count += MUST_EQ(false, xcl.is_held());

   //- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
   // Test unlock errors
   xcl.reset();                     // (Reset: No latch held)
   try {                            // SHR unlock, no lock held
     shr.unlock();
     error_count += MUST_NOT(Fail to throw an exception);
   } catch(std::runtime_error& X) {
     if( opt_verbose )
       debugf("%4d ..As expected: %s\n", __LINE__, X.what());
   }
   error_count += MUST_EQ(shr.count, 0);

   try {                            // XCL unlock, no lock held
     xcl.unlock();
     error_count += MUST_NOT(Fail to throw an exception);
   } catch(std::runtime_error& X) {
     if( opt_verbose )
       debugf("%4d ..As expected: %s\n", __LINE__, X.what());
   }
   error_count += MUST_EQ(shr.count, 0);

   try {                            // XCL unlock with only SHR lock held
     shr.lock();
     xcl.unlock();
     error_count += MUST_NOT(Fail to throw an exception);
   } catch(std::runtime_error& X) {
     if( opt_verbose )
       debugf("%4d ..As expected: %s\n", __LINE__, X.what());
   }
   error_count += MUST_EQ(shr.count, 1);

   //- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
   // Test upgrade/downgrade
   xcl.reset();                     // (Reset: No latch held)

   try {                            // ERROR: Test upgrade without SHR held
     xcl.upgrade();
     error_count += MUST_NOT(Fail to throw an exception);
   } catch(std::runtime_error& X) {
     if( opt_verbose )
       debugf("%4d ..As expected: %s\n", __LINE__, X.what());
   }

   try {                            // ERROR: Downgrade when not held
     xcl.downgrade();
   } catch(std::runtime_error& X) {
     if( opt_verbose )
       debugf("%4d ..As expected: %s\n", __LINE__, X.what());
   }

   try {                            // ERROR: Downgrade when XCL not held
     shr.lock();
     xcl.downgrade();
   } catch(std::runtime_error& X) {
     if( opt_verbose )
       debugf("%4d ..As expected: %s\n", __LINE__, X.what());
   }

   try {                            // Upgrade from SHR state
     xcl.upgrade();
     error_count += MUST_EQ(HONE,  shr.count.load());
     error_count += MUST_EQ(true,  shr.is_held());
     error_count += MUST_EQ(true,  xcl.is_held());
   } catch(std::runtime_error& X) {
     error_count += MUST_NOT(Fail to upgrade SHR latch);
   }

   try {                            // Downgrade after upgrade
     error_count += MUST_EQ(HONE,  shr.count.load()); // Verify upgrade
     error_count += MUST_EQ(true,  shr.is_held());
     error_count += MUST_EQ(true,  xcl.is_held());
     xcl.downgrade();
     error_count += MUST_EQ(true,  shr.is_held());
     error_count += MUST_EQ(false, xcl.is_held());
   } catch(std::runtime_error& X) {
     error_count += MUST_NOT(Fail to downgrade XCL latch);
   }

   //- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
   // Test try_reserve
   xcl.reset();                     // (Reset: No latch held)
   if( xcl.try_reserve() )
   {
     error_count += MUST_EQ(HBIT,  shr.count.load());
     error_count += MUST_EQ(true,  shr.is_held());
     error_count += MUST_EQ(true,  xcl.is_held());
   } else {
     error_count += MUST_NOT(Fail to reserve exclusive latch);
   }

   try {                            // ERROR: Reserve while reserved
     if( xcl.try_reserve() )
       error_count += MUST_NOT(Fail to reserve while reserved);

     error_count += MUST_NOT(Fail to throw an exception);
   } catch(std::runtime_error& X) {
     if( opt_verbose )
       debugf("%4d ..As expected: %s\n", __LINE__, X.what());
   }

   try {                            // (Error recovery must release Latch)
     xcl.try_reserve();
     error_count += MUST_EQ(HBIT,  shr.count.load()); // Verify reservation
     error_count += MUST_EQ(true,  shr.is_held());
     error_count += MUST_EQ(true,  xcl.is_held());
     xcl.unlock();
   } catch(std::runtime_error& X) {
     error_count += MUST_NOT(Fail to release reserve);
   }

   return error_count;
}

//----------------------------------------------------------------------------
//
// Subroutine-
//       test_Misc
//
// Purpose-
//       Miscellaneous tests.
//
//----------------------------------------------------------------------------
static inline int
   test_Misc( void )                // Miscellaneous tests
{
   if( opt_verbose )
     debugf("\ntest_Misc\n");

   int                 error_count= 0; // Number of errors encountered

   // Test utility.h (utility::dump tested separately)
   using namespace PUB::utility;
   using PUB::utility::atoi;
   using PUB::utility::atol;
   using PUB::utility::atox;
   using PUB::utility::demangle;

   errno= 0;                        // No error

   //-------------------------------------------------------------------------
   // Test atoi, atol, atox
   error_count += MUST_EQ(atoi("1234567890"), 1234567890);
   error_count += MUST_EQ(atol("123456789012345"), 123456789012345L);
   error_count += MUST_EQ(atox("12abcdefABCDEF"), 0x12abcdefABCDEF);
   error_count += MUST_EQ(atol("0x1234567890"), 0x1234567890L);
   error_count += MUST_EQ(atoi("  1234567890  "), 1234567890);

   error_count += MUST_EQ(strcmp(skip_space("  abcd  "), "abcd  "), 0);
   error_count += MUST_EQ(strcmp(find_space("abcd  efgh"), "  efgh"), 0);

   error_count += MUST_EQ(*skip_space("  "), '\0');
   error_count += MUST_EQ(*find_space("abcdefgh"), '\0');

   error_count += MUST_EQ(errno, 0);

   errno= 0; atoi("");
   error_count += MUST_EQ(errno, EINVAL);
   errno= 0; atoi("0x");
   error_count += MUST_EQ(errno, EINVAL);
   errno= 0; atoi("0x0100000000");
   error_count += MUST_EQ(errno, ERANGE);

   errno= 0;
   error_count += MUST_EQ(atoi(" 2147483647"),  2147483647);
   error_count += MUST_EQ(errno, 0);

   errno= 0;
   error_count += MUST_EQ(atoi("+2147483647"), +2147483647);
   error_count += MUST_EQ(errno, 0);

   errno= 0; atoi("2147483648");
   error_count += MUST_EQ(errno, ERANGE);

   errno= 0;
   error_count += MUST_EQ(atoi("-2147483648"), INT_MIN);
   error_count += MUST_EQ(errno, 0);
   if( opt_hcdm )
     printf("%4d %2d, %d\n", __LINE__, errno, atoi("-2147483648"));

   errno= 0; atoi("-2147483649");
   error_count += MUST_EQ(errno, ERANGE);
   if( opt_hcdm )
     printf("%4d %2d, %u\n", __LINE__, errno, atoi("-2147483649"));

   errno= 0;
   error_count += MUST_EQ(atoi(" 0x80000000"), INT_MIN);
   error_count += MUST_EQ(errno, 0);
   if( opt_hcdm )
     printf("%4d %2d, 0x%x\n", __LINE__, errno, atoi(" 0x80000000"));

   errno= 0; atoi(" 0x100000000");
   error_count += MUST_EQ(errno, ERANGE);
   if( opt_hcdm )
     printf("%4d %2d, 0x%x\n", __LINE__, errno, atoi(" 0x100000000"));

   errno= 0;
   error_count += MUST_EQ(atol(" 9223372036854775807"), 9223372036854775807L);
   error_count += MUST_EQ(errno, 0);
   if( opt_hcdm )
     printf("%4d %2d, %ld\n", __LINE__, errno, atol(" 9223372036854775807"));

   errno= 0;
   error_count += MUST_EQ(atol("+9223372036854775807"), +9223372036854775807L);
   error_count += MUST_EQ(errno, 0);
   if( opt_hcdm )
     printf("%4d %2d, %ld\n", __LINE__, errno, atol("+9223372036854775807"));

   errno= 0; atol(" 9223372036854775808");
   error_count += MUST_EQ(errno, ERANGE);
   if( opt_hcdm )
     printf("%4d %2d, %ld\n", __LINE__, errno, atol(" 9223372036854775808"));

   errno= 0;
   error_count += MUST_EQ(atol("-9223372036854775808"), LONG_MIN);
   error_count += MUST_EQ(errno, 0);
   if( opt_hcdm )
     printf("%4d %2d, %ld\n", __LINE__, errno, atol("-9223372036854775808"));

   errno= 0; atol("-9223372036854775809");
   error_count += MUST_EQ(errno, ERANGE);
   if( opt_hcdm )
     printf("%4d %2d, %ld\n", __LINE__, errno, atol("-9223372036854775809"));

   errno= 0;
   error_count += MUST_EQ(atol(" 0X8000000000000000"), LONG_MIN);
   error_count += MUST_EQ(errno, 0);
   if( opt_hcdm )
     printf("%4d %2d, 0x%lx\n", __LINE__, errno, atol(" 0X8000000000000000"));

   errno= 0; atol(" 0X10000000000000000");
   error_count += MUST_EQ(errno, ERANGE);
   if( opt_hcdm )
     printf("%4d %2d, 0x%lx\n", __LINE__, errno, atol(" 0X10000000000000000"));

   // Regression error checks
   errno= 0; atol("20000000000000000000");
   error_count += MUST_EQ(errno, ERANGE);
   if( opt_hcdm )
     printf("%4d %2d, %ld\n", __LINE__, errno, atol("20000000000000000000"));

   errno= 0;
   error_count += MUST_EQ(atol("000000000000000000000"), 0);
   error_count += MUST_EQ(errno, 0);
   if( opt_hcdm )
     printf("%4d %2d, %lu\n", __LINE__, errno, atol("000000000000000000000"));

   errno= 0;
   error_count += MUST_EQ(atol("000000000000000000003"), 3);
   error_count += MUST_EQ(errno, 0);
   if( opt_hcdm )
     printf("%4d %2d, %lu\n", __LINE__, errno, atol("000000000000000000003"));

   errno= 0; atoui("18446744073709551615");
   error_count += MUST_EQ(errno, ERANGE);
   if( opt_hcdm )
     printf("%4d %2d, %u\n", __LINE__, errno, atoui("18446744073709551615"));

   errno= 0;
   error_count += MUST_EQ(atoul("18446744073709551615"), ULONG_MAX);
   error_count += MUST_EQ(errno, 0);
   if( opt_hcdm )
     printf("%4d %2d, %lu\n", __LINE__, errno, atoul("18446744073709551615"));

   errno= 0; atoul("18446744073709551616");
   error_count += MUST_EQ(errno, ERANGE);
   if( opt_hcdm )
     printf("%4d %2d, %lu\n", __LINE__, errno, atoul("18446744073709551616"));

   errno= 0; atoul("20000000000000000000");
   error_count += MUST_EQ(errno, ERANGE);
   if( opt_hcdm )
     printf("%4d %2d, %lu\n", __LINE__, errno, atoul("20000000000000000000"));

   //-------------------------------------------------------------------------
   // Test utility::to_string(std::thread::id)
   std::thread::id tid= std::this_thread::get_id();
   if( opt_verbose )
     printf("std::thread::id(%s)\n", utility::to_string(tid).c_str());

   //-------------------------------------------------------------------------
   // Test wildchar
static constexpr const char* const good=
       "Now is the time for all GOOD men to come to the aid of their party.";
static constexpr const char* const lazy=
       "The quick Brown fox jumps over the lazy dog.";
static constexpr const char* const star=
       "The quick Brown fox jump* over the *star* dog.";

   error_count += VERIFY( wildchar::strcmp("*", "anything") == 0);
   error_count += VERIFY( wildchar::strcmp("*", "") == 0);
   error_count += VERIFY( wildchar::strcmp("this", "this") == 0);
   error_count += VERIFY( wildchar::strcmp("this", "that") != 0);
   error_count += VERIFY( wildchar::strcmp("some*ing", "something") == 0);
   error_count += VERIFY( wildchar::strcmp("s?me*ing", "someDing") == 0);
   error_count += VERIFY( wildchar::strcmp("s?me*ing", "soMEDing") != 0);

   error_count += VERIFY( wildchar::strcasecmp("*", "ANYTHING") == 0);
   error_count += VERIFY( wildchar::strcasecmp("*", "") == 0);
   error_count += VERIFY( wildchar::strcasecmp("ThIs", "tHiS") == 0);
   error_count += VERIFY( wildchar::strcasecmp("this", "that") != 0);
   error_count += VERIFY( wildchar::strcasecmp("some*ing", "something") == 0);
   error_count += VERIFY( wildchar::strcasecmp("s?me*ing", "something") == 0);
   error_count += VERIFY( wildchar::strcasecmp("s?me*ing", "soMEthing") == 0);

   error_count += VERIFY( wildchar::strcmp("*Brown*dog?", lazy) == 0);
   error_count += VERIFY( wildchar::strcmp("The*brown*LAZY*", lazy) != 0);
   error_count += VERIFY( wildchar::strcmp("*dog.", lazy) == 0);
   error_count += VERIFY( wildchar::strcmp("*DOG*", lazy) != 0);
   error_count += VERIFY( wildchar::strcmp("The*", lazy) == 0);
   error_count += VERIFY( wildchar::strcmp("Now*", lazy) != 0);
   error_count += VERIFY( wildchar::strcmp("Now*", good) == 0);
   error_count += VERIFY( wildchar::strcmp("Now is the time*to*party?", good) == 0);

   error_count += VERIFY( wildchar::strcasecmp("*brOWN*dog?", lazy) == 0);
   error_count += VERIFY( wildchar::strcasecmp("The*brown*LAZY*", lazy) == 0);
   error_count += VERIFY( wildchar::strcasecmp("*dog.", lazy) == 0);
   error_count += VERIFY( wildchar::strcasecmp("*DOG*", lazy) == 0);
   error_count += VERIFY( wildchar::strcasecmp("THE*", lazy) == 0);
   error_count += VERIFY( wildchar::strcasecmp("NOW*", lazy) != 0);
   error_count += VERIFY( wildchar::strcasecmp("NOW*", good) == 0);
   error_count += VERIFY( wildchar::strcasecmp("**NOW* is THE time*to **PARTY**", good) == 0);

   error_count += VERIFY( wildchar::strcmp("*fox jump\\* over*dog.", star) == 0);
   error_count += VERIFY( wildchar::strcmp("*fox jump\\* over*DOG.", star) != 0);
   error_count += VERIFY( wildchar::strcmp("*DOG*", star) != 0);
   error_count += VERIFY( wildchar::strcmp("The*\\*star\\*", star) != 0);
   error_count += VERIFY( wildchar::strcmp("THE*", star) != 0);
   error_count += VERIFY( wildchar::strcmp("*\\*star\\* DOG.", star) != 0);

   error_count += VERIFY( wildchar::strcasecmp("*fox jump\\* over*dog.", star) == 0);
   error_count += VERIFY( wildchar::strcasecmp("*fox JUMP\\* over*DOG.", star) == 0);
   error_count += VERIFY( wildchar::strcasecmp("*DOG*", star) == 0);
   error_count += VERIFY( wildchar::strcasecmp("The*\\*star\\*", star) != 0);
   error_count += VERIFY( wildchar::strcasecmp("* the \\*star\\* DOG.", star) == 0);

   //-------------------------------------------------------------------------
   // Test demangle
   string S= demangle(typeid(pub::utility::demangle));
   error_count += VERIFY(S == "std::string (std::type_info const&)");

   error_count += VERIFY(demangle(typeid(nullptr)) == "decltype(nullptr)");

   Exception* X= new IndexException("IX test");
   error_count += VERIFY(demangle(typeid(*X)) == "pub::IndexException");
   error_count += VERIFY(X->get_class_name()  == "pub::IndexException");
   delete X;

   if( opt_verbose ) {
     const std::type_info& type= typeid(pub::utility::demangle);
     printf("demangle type(%s)\n", type.name());
     printf("demangle name(%s)\n", demangle(type).c_str());
   }

   return error_count;
}

//----------------------------------------------------------------------------
//
// Subroutine-
//       test_mutex
//
// Purpose-
//       Test mutex.h
//
//----------------------------------------------------------------------------
static PUB::mutex f1_mutex;         //

static void f1(PUB::mutex* mutex)   // The waiter thread
{  if( opt_verbose )
     debugf("f1(%p)\n", mutex);

   mutex->lock();
   f1_mutex.unlock();
}

static void f2(PUB::mutex* mutex)   // The poster thread
{  if( opt_verbose )
     debugf("f2(%p)\n", mutex);

   f1_mutex.lock();

   mutex->unlock();
}

static inline int
   test_mutex( void )               // Test mutex.h
{
   if( opt_verbose )
     debugf("\ntest_mutex\n");

   int                 error_count= 0; // Number of errors encountered

   {{{{
     PUB::mutex mutex;

     if( opt_verbose ) {
       debugf("Initial state:\n");
       dump(&mutex, sizeof(mutex));
     }

     mutex.lock();
     if( opt_verbose ) {
       debugf("\nLocked (via lock) state:\n");
       dump(&mutex, sizeof(mutex));
     }

     error_count += VERIFY( mutex.try_lock() == false );

     mutex.unlock();
     if( opt_verbose ) {
       debugf("\nUnlocked state again:\n");
       dump(&mutex, sizeof(mutex));
     }

     error_count += VERIFY( mutex.try_lock() == true );
     if( opt_verbose ) {
       debugf("\nLocked (via try_lock) state:\n");
       dump(&mutex, sizeof(mutex));
     }
   }}}} // (Invokes mutex destructor, tests exit while locked)

   // Verify unlock by an alternate thread
   PUB::mutex local_mutex;         // For inter-thread unlock test
   f1_mutex.lock();

   std::thread t1(f1, &local_mutex);
   std::thread t2(f2, &local_mutex);
   t2.join();                       // Wait for thread[2]
   t1.join();                       // Wait for thread[1]

   error_count += VERIFY( local_mutex.try_lock() == true );

   return error_count;
}

//----------------------------------------------------------------------------
//
// Subroutine-
//       test_Reporter
//
// Purpose-
//       Test ~/src/cpp/inc/pub/Reporter.h
//
//----------------------------------------------------------------------------
static inline int
   test_Reporter( void )
{
   typedef pub::Reporter    Reporter;
   typedef Reporter::Record Record;

   if( opt_verbose )
     debugf("\ntest_Reporter:\n");

   int error_count= 0;              // Error counter

   Reporter reporter;
   Reporter::set(&reporter);
   error_count += VERIFY( Reporter::get() == &reporter );
   SampleRecord one("one");
   SampleRecord two("two");

   reporter.insert(&one);
   Reporter::get()->insert(&two);   // Using the global Reporter

   // Do something that updates one.stat and two.stat
   one.stat.inc(); one.stat.inc(); one.stat.inc(); one.stat.dec();
   two.stat.inc(); two.stat.inc();

   // Verify the report (Requires opt_verbose)
   if( opt_verbose ) {
     // Report using multiple display methods.

     // Report defining a lambda function for output
     debugf("\nVia lambda function\n");
     reporter.report([](Record& record) {
       std::cout << "lambda " << record.h_report() << "\n";
     }); // reporter.report

     // Report using a separate simple struct to define an operator() function.
     // (The simple struct is copy constructable)
     debugf("\nVia simple struct\n");
     reporter.report(SampleReport());

     // Report using the operator() function in SampleRecord.
     debugf("\nVia operator()\n");
     reporter.report(SampleRecord());

     // Report using pub::Reporter::Record::operator().
     debugf("\nVia Reporter::Record::operator()\n");
     reporter.report(Reporter::Record());

     // Report using System::debug
     debugf("\nVia System::debug\n");
     System::debug("System::debug Reporter test");

     std::cout << "\nRESET\n";
     Reporter::get()->reset();
     reporter.report([](Record& record) {
       std::cout << "reset0 " << record.h_report() << "\n";
     }); // reporter.report

     std::cout << "\nREMOVE\n";
     Reporter::get()->remove(&two); // Remove using the global Reporter
     reporter.report([](Record& record) {
       std::cout << "remove " << record.h_report() << "\n";
     }); // reporter.report
   }

   return error_count;
}

//----------------------------------------------------------------------------
//
// Subroutine-
//       test_Signals
//
// Purpose-
//       Test Signals.h
//
//----------------------------------------------------------------------------
static inline int
   test_Signals( void )             // Test Signals.h
{
   if( opt_verbose )
     debugf("\ntest_Signals\n");

   int                 error_count= 0; // Number of errors encountered

   static int          A_counter= 0; // Number of A clicks
   static int          B_counter= 0; // Number of B clicks

   using namespace PUB::signals;

   // pub::signals::MyEvent is the parameter to the Event handler
   struct MyEvent : public pub::signals::Event_t { // Our event type
     float             X;           // X value
     float             Y;           // Y value

     MyEvent(float X_, float Y_) : X(X_), Y(Y_) {}

     int               index= 0;    // (Tests local variables, pass by ref)
   }; // struct MyEvent

   using click_conn=   Connector;
   using click_event=  MyEvent;
   using click_signal= Signal;

   struct gui_element : public pub::Named {
     click_signal      clicked;     // Our Signal

     // When a mouse_down Event occurs, drive our Signal Listeners
     void mouse_down(float X,float Y)
     { MyEvent E(X,Y); clicked.signal(E); }

     gui_element(const char* name= nullptr) : Named(name) {}
   };

   // Define some Listener functions.
   // Here the functions are defined using operator() methods.
   struct Listener_A {
     void operator()(Event_t& _E) {
       click_event& E= static_cast<click_event&>(_E);
       A_counter++;
       if( opt_verbose )
         debugf("SA: A was counted for %.0f,%.0f\n", E.X, E.Y);
     }
   };

   struct Listener_B {
     void operator()(Event_t& _E) {
       click_event& E= static_cast<click_event&>(_E);
       B_counter++;
       if( opt_verbose )
         debugf("SB: B was counted for %.0f,%.0f\n", E.X, E.Y);
     }
   };

   // Define some gui_elements (Signal containers)
   gui_element A("A"); // The "A" gui_element
   gui_element B("B"); // The "B" gui_element

   // Define some (currently unused) Connections.
   click_conn connection_1;
   click_conn connection_2;

   // Here we define Listener functions at the same time that we initialize
   // their associated Connections
   connection_1= A.clicked.connect([](Event_t& _E) {
       click_event& E= static_cast<click_event&>(_E);
       A_counter++;
       if( opt_verbose )
         debugf("LA: A was counted for %.0f,%.0f\n", E.X, E.Y);
   });

   connection_2= B.clicked.connect([](Event_t& _E) {
       click_event& E= static_cast<click_event&>(_E);
       B_counter++;
       if( opt_verbose )
         debugf("LB: B was counted for %.0f,%.0f\n", E.X, E.Y);
   });

   // A has one connection, B has one connection
   if( opt_verbose ) {
     verbosely(__LINE__);
     A.clicked.debug("A");
     B.clicked.debug("B");

     connection_1.debug("c_1");
     connection_2.debug("c_2");
   }

   // (Fake) Events occur! Verify results.
   A.mouse_down(__LINE__, -1);
   B.mouse_down(-1, __LINE__);
   error_count += MUST_EQ(A_counter, 1);
   error_count += MUST_EQ(B_counter, 1);
   error_count += VERIFY(B_counter == 1);

   // Create a temporary connector. Its destructor will be called when it goes
   // out of scope.
   {{{{ // (Begin scope)
     // Create a temporary Connector and its associated Listener
     auto temporary= A.clicked.connect([](Event_t& _E)
     {
       click_event& E= static_cast<click_event&>(_E);
       A_counter++;
       if( opt_verbose )
         debugf("LT: A was counted for %.0f,%.0f\n", E.X, E.Y);
     });

     // A has two connections, B has one connection
     if( opt_verbose )
       A.clicked.debug("temporary in-scope");

     // (Fake) Events occur! Verify results.
     A.mouse_down(1, 0);
     B.mouse_down(0, 1);
     error_count += MUST_EQ(A_counter, 3);
     error_count += MUST_EQ(B_counter, 2);
   }}}} // (End scope. temporary's destructor is invoked.)
   // temporary is out of scope: A has one connection, B has one connection

   // Next we overwrite the B connection_2 with the A connection_1,
   // leaving connection_1 empty and connection_2 with the A connection.
   connection_2= std::move(connection_1);
   if( opt_verbose ) {
     verbosely(__LINE__);
     A.clicked.debug("A");
     B.clicked.debug("B");

     connection_1.debug("c_1");
     connection_2.debug("c_2");
   }

   // (Fake) Events occur! Verify results.
   A.mouse_down(2, 0);
   B.mouse_down(0, 2);
   error_count += MUST_EQ(A_counter, 4);
   error_count += MUST_EQ(B_counter, 2);

   // Add a Listener_B Connector to the A.clicked Signal
   click_conn more= A.clicked.connect(Listener_B()); // Clicking A now counts B!
   if( opt_verbose ) {
     A.clicked.debug("A has a Listener_B");
   }

   // (Fake) Events occur! Verify results.
   A.mouse_down(3, 0);              // Increments A_counter and B_counter
   error_count += MUST_EQ(A_counter, 5);
   error_count += MUST_EQ(B_counter, 3);

   // B.mouse_down does nothing. (There's no assocated Connector.)
   B.mouse_down(0, 3);              // Yet another fake Event occurs!
   error_count += MUST_EQ(A_counter, 5);
   error_count += MUST_EQ(B_counter, 3); // (A has a Listener that increments B)

   // This would be a usage error if we weren't doing it on purpose.
   // The Connector is created but not saved, so it's immediately deleted.
   // It has no effect.
   B.clicked.connect(Listener_B()); // *REMOVE THIS WHEN IT'S COMPILE CHECKED*
   if( opt_verbose ) {
     B.clicked.debug("B doesn't have any Listeners, oopsie");
   }

   A.mouse_down(4, 0);              // Another (fake) Event! Check results
   error_count += MUST_EQ(A_counter, 6);
   error_count += MUST_EQ(B_counter, 4);

   // B.mouse_down still does nothing.
   B.mouse_down(0, 4);              // Might expect B_counter == 5
   error_count += MUST_EQ(A_counter, 6);
   error_count += MUST_EQ(B_counter, 4); // But connection does not exist

   //-------------------------------------------------------------------------
   // Test Signal::reset()
   A.clicked.reset();
   B.clicked.reset();

   A.mouse_down(-5, 0);
   B.mouse_down(0, -5);
   error_count += MUST_EQ(A_counter, 6); // (Unchanged)
   error_count += MUST_EQ(B_counter, 4); // (Unchanged)

   //-------------------------------------------------------------------------
   // Test Connection::reset()
   verbosely(__LINE__);
   connection_1= A.clicked.connect(Listener_A()); // Make connection
   connection_1.reset();            // Break connection

   verbosely(__LINE__); A.mouse_down(-6, 0);
   verbosely(__LINE__); B.mouse_down(0, -6);
   error_count += MUST_EQ(A_counter, 6); // (Unchanged)
   error_count += MUST_EQ(B_counter, 4); // (Unchanged)

   //-------------------------------------------------------------------------
   // Test multiple connections, 17 A's and 16 B's, and while we're at it also
   // test local variable capture and Event's pass by reference implementation.
   verbosely(__LINE__);
   int A2= 0, B2= 0;
   click_conn l_array[33];
   for(int i= 0; i<33; i++)
   {
     if( i & 1 ) { // Capture order isn't important
       l_array[i]= B.clicked.connect([i, &error_count, &B2](Event_t& _E) {
         MyEvent& event= static_cast<MyEvent&>(_E);
         B2++;
         if( opt_verbose > 1 ) {
           debugf("B.click i(%2d) event.index(%2d) B2(%2d)\n"
                 , i, event.index, B2);
         }

         // Test: local variable "i", pass by reference "event.index"
         error_count += VERIFY( event.index == i - 1);
         event.index += 2;
       });
     } else { // (Address capture notation == capture by reference)
       l_array[i]= A.clicked.connect([i, &A2, &error_count](Event_t& _E) {
         MyEvent& event= static_cast<MyEvent&>(_E);
         A2++;
         if( opt_verbose > 1 ) {
           debugf("A.click i(%2d) event.index(%2d) A2(%2d)\n"
                 , i, event.index, A2);
         }

         // Test: local variable "i", pass by reference "event.index"
         error_count += VERIFY( event.index == i);
         event.index += 2;
       });
     }
   }
   if( opt_verbose ) {
     A.clicked.debug("A");
     B.clicked.debug("B");
   }
   A.mouse_down(-17, 0);            // ONE fake Event, 17 Connectors
   B.mouse_down(0, -16);            // ONE fake Event, 16 Connectors
   error_count += MUST_EQ(A2, 17);
   error_count += MUST_EQ(B2, 16);

   for(int i= 0; i<33; i++)         // (Reset the Connectors)
     l_array[i].reset();

   return error_count;
}

//----------------------------------------------------------------------------
//
// Subroutine-
//       test_String
//
// Purpose-
//       (OBSOLETE) test ~/src/cpp/inc/pub/String.h
//
//----------------------------------------------------------------------------
#if 0
static inline int
   test_String( void )              // Test pub/String.h
{
   if( opt_verbose )
     debugf("\ntest_String\n");

   int                 error_count= 0; // Number of errors encountered

   pub::String ps= "The pub::String";
   std::string ss= "The std::string";

   error_count += VERIFY( ps == "The pub::String" );
   error_count += VERIFY( "The std::string" == ss );

   #ifdef TEST_COMPILE_ERRORS // - - - - - - - - - - - - - - - - - - - - - - -
     error_count += VERIFY( "The pub::String" == ps ); // No reverse comparison
     cout << "a) '" << ( ps += " abcd" ) << "'\n"; // No implicit conversion
   #endif // - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

   ss= ( (std::string)ps += " abcd" );
   error_count += VERIFY( ps == "The pub::String" );
   error_count += VERIFY( ss == "The pub::String abcd" );
   if( opt_verbose ) {
     cout << "1) ps: '" << ps << "'\n";
     cout << "   ss: '" << ss << "'\n";
   }

   ss= ( (std::string&)ps += " abcd" );
   error_count += VERIFY( ps == "The pub::String abcd" );
   error_count += VERIFY( ss == "The pub::String abcd" );
   if( opt_verbose ) {
     cout << "2) ps: '" << ps << "'\n";
     cout << "   ss: '" << ss << "'\n";
   }

   ss= ( ps.get_string() += " efgh" );
   error_count += VERIFY( ps == "The pub::String abcd efgh" );
   error_count += VERIFY( ss == "The pub::String abcd efgh" );
   if( opt_verbose ) {
     cout << "3) ps: '" << ps << "'\n";
     cout << "   ss: '" << ss << "'\n";
   }

   return error_count;
}
#endif

//----------------------------------------------------------------------------
//
// Subroutine-
//       test_TEST
//
// Purpose-
//       Test case example, tests TEST.H functions.
//
//----------------------------------------------------------------------------
static inline int
   test_TEST( void )                // Test TEST.H
{
   if( opt_verbose )
     debugf("\ntest_TEST\n");

   int                 error_count= 0; // Number of errors encountered

   // This tests the TEST.H macros, including error cases
   int one= 1;
   int two= 1;
   std::thread::id is_thread= std::this_thread::get_id();
   std::thread::id no_thread;

   error_count += VERIFY(1 == 1);
   error_count += VERIFY(1 == 2);
                 debugf("%4d: Error expected\n", __LINE__ - 1);
   error_count += MUST_EQ(one, 1);
   error_count += MUST_EQ(two, 2);
                 debugf("%4d: Error expected\n", __LINE__ - 1);
   error_count += MUST_NOT(Sample error description);
                 debugf("%4d: Error expected\n", __LINE__ - 1);
   error_count += MUST_EQ(is_thread, is_thread);
   error_count += MUST_EQ((std::thread::id&)no_thread, no_thread);
   error_count += MUST_EQ((std::thread::id&)is_thread, no_thread);
                 debugf("%4d: Error expected\n", __LINE__ - 1);
   error_count += MUST_EQ(no_thread, is_thread);
                 debugf("%4d: Error expected\n", __LINE__ - 1);

   return error_count != 5;
}

//----------------------------------------------------------------------------
//
// Subroutine-
//       test_dirty
//
// Purpose-
//       A quick and dirty test. (It's occasionally used for debugging.)
//
//----------------------------------------------------------------------------
static inline int
   test_dirty( void )
{
   if( opt_verbose )
     debugf("\ntest_dirty\n");

   int error_count= 0;              // Error counter

   return error_count;
}

//----------------------------------------------------------------------------
//
// Subroutine-
//       test_Trace
//
// Purpose-
//       Test Trace.h
//
//----------------------------------------------------------------------------
static inline int
   test_Trace( void )               // Test Trace.h
{
   using _LIBPUB_NAMESPACE::Trace;

   debugf("\ntest_Trace\n");

   int                 error_count= 0; // Number of errors encountered
   uint32_t            size;        // Working size

   // Define our Trace::Record
   typedef PUB::Trace::Record Record;
   Record* record= nullptr;         // Working Record*

   // Allocate the Trace table
   uint32_t table_size= 0x00020000; // Desired table space
   table_size += sizeof(PUB::Trace); // Address trim allowance
   table_size += sizeof(PUB::Trace); // For header
   table_size += 7;                 // Insure tail trim
   void*    table_addr= malloc(table_size);
   memset(table_addr, 'T', table_size);
   Trace* trace= Trace::make(table_addr, table_size);
   Trace::table= trace;
   utility::dump(Debug::get()->get_FILE(), table_addr, table_size, table_addr);

   // Initialization tests
   if( sizeof(Trace) != trace->zero ) {
     error_count++;
     debugf("%4d sizeof(Trace)(%zd) != trace->zero(%d)\n", __LINE__,
            sizeof(Trace), trace->zero);
   }

   //-------------------------------------------------------------------------
   // Test Trace methods, initializing the Trace storage
   tracef("\n");
   for(uint32_t i= 0; i<table_size+12; i++) // 32 wraps + extra
   {
       record= (Record*)Trace::storage_if(sizeof(Record));
       if( record ) {
         record->trace(".FOO", 254);
         uint32_t* offset= (uint32_t*)(record->value);
         *offset= htobe32((char*)offset - (char*)trace);
       }
   }
   trace->dump();                   // Look and see

   // This test is designed to only show interesting records.
   tracef("\nTest wrap clear\n");
   memset((char*)trace + sizeof(Trace), 0, trace->size-sizeof(Trace));
   size= trace->size - 512;
   trace->allocate(size);
   trace->dump();                   // Look and see
   tracef("\n");                    // Look and see (unformatted)
   utility::dump(Debug::get()->get_FILE(), table_addr, table_size, table_addr);

   //-------------------------------------------------------------------------
   // Size error tests
   size= trace->size - trace->zero;
   record= (Record*)trace->allocate(size);
   if( record == nullptr) {
     error_count++;
     debugf("%4d Full length Record NOT allocated\n", __LINE__);
   }

   record= (Record*)trace->allocate(0);
   if( record ) {
     error_count++;
     debugf("%4d Zero length Record allocated\n", __LINE__);
   }

   record= (Record*)trace->allocate(size + 1);
   if( record ) {
     error_count++;
     debugf("%4d Over-length Record allocated\n", __LINE__);
   }

   // Arithmetic overflow error requires an overly large table
   size= Trace::TABLE_SIZE_MAX;
   void* addr= malloc(size);
   if( addr == nullptr )
     debugf("%4d Unable to malloc(%d)\n", __LINE__, size);

   if( addr ) {                     // Check arithmetic overflow?
     Trace* table= Trace::make(addr, size); // We need a mondo table

     // Prepare to create an overflow condition
     void* record= table->allocate(table->size - 512);
     if( record == nullptr) {
       error_count++;
       debugf("%4d Large Record NOT allocated\n", __LINE__);
     }

     record= table->allocate(4096); // Allocate, arithmetic overflow
     if( record ) {
       error_count++;
       debugf("%4d Arithmetic overflow not detected\n", __LINE__);
       memset(record, 'R', 4096);
       table->dump();
     }
     free(addr);
   }

   //-------------------------------------------------------------------------
   // Check all Trace::trace methods
   memset(table_addr, 'T', table_size); // Refresh the trace table
   trace= Trace::make(table_addr, table_size);
   Trace::table= trace;

   Trace::Record* R= Trace::trace(32);
   strcpy((char*)R, "Ain't this a dandy little trace record?");

   // Note: The unit field isn't set, so the 'rd?\0' from "record?" remains.
   Trace::trace(".CPU");            // (First byte reserved for CPU ID)

   Trace::trace(".ONE", 0xC0DEC0DE);
   Trace::trace(".TWO", "Code");
   Trace::trace("INFO", 0x0732, "This is trace info"); // (Truncated)
   Trace::trace("UNIT", "unit");
   Trace::trace(".one", ".W01", (void*)0x76543210'ffff0000L);
   Trace::trace(".two", ".W02", (void*)0x76543211'ffff0001L
                              , (void*)0x76543212'ffff0002L);
   Trace::trace("MORE", "more", (void*)0x7654321A'ffff000AL
                              , (void*)0x7654321B'ffff000BL
                              , (void*)0x7654321C'ffff000CL
                              , (void*)0x7654321D'ffff000DL
                              , (void*)0x7654321E'ffff000EL
                              , (void*)0x7654321F'ffff000FL);
   trace->dump();

   //-------------------------------------------------------------------------
   // Deactivation error tests
   trace->deactivate();
   record= (Record*)Trace::storage_if(sizeof(Record));
   if( record ) {
     error_count++;
     debugf("%4d Record allocated while trace inactive\n", __LINE__);
   }

   trace->flag[Trace::X_HALT]= 0;   // (Permitted)
   record= (Record*)Trace::storage_if(sizeof(Record));
   if( record == nullptr ) {
     error_count++;
     debugf("%4d Unable to reactivate trace\n", __LINE__);
   }

   Trace::table= nullptr;           // Disable global trace
   record= (Record*)Trace::storage_if(sizeof(Record));
   if( record ) {
     error_count++;
     debugf("%4d Record allocated while Trace::table == nullptr\n", __LINE__);
   }

   //-------------------------------------------------------------------------
   // Clean up and exit
   free(table_addr);
   if( error_count == 0 )
     printf("Examine debug.out to verify proper operation\n");

   return error_count;
}

//----------------------------------------------------------------------------
//
// Subroutine-
//       main
//
// Purpose-
//       Mainline code.
//
//----------------------------------------------------------------------------
extern int                          // Return code
   main(                            // Mainline code
     int             argc,          // Argument count
     char*           argv[])        // Argument array
{
   Wrapper  tc= opts;               // The test case wrapper
   Wrapper* tr= &tc;                // A test case wrapper pointer

   tc.on_info([]()
   {
     fprintf(stderr, "  --all\t\tRun all regression tests\n"
                     "  --dump\tutility.h dump() test\n"
                     "  --latch\tLatch.h regression test\n"
                     "  --report\tReporter.h regression test\n"
                     "  --signals\tsignals::Signal.h regression test\n"
                     "  --trace\tTrace.h debug.out test\n"
            );
   });

   tc.on_init([](int argc, char* argv[]) // (Unused in this sample)
   { (void)argc; (void)argv;        // (Unused arguments)
     #ifdef HCDM
       opt_hcdm= true;
     #endif

     return 0;
   });

   tc.on_parm([](std::string name, const char* value)
   {
     if( opt_hcdm )
       debugf("on_parm(%s,%s)\n", name.c_str(), value);

     if( name == "all" ) {
       if( opt_hcdm ) {             // Note: specify --hcdm *BEFORE* --all
         opt_TEST= true;            // Only set here, with --hcdm
       }

       opt_diag= true;
       opt_dict= true;
       // opt_dump= true;           // Select separately (needs validation)
       opt_latch= true;
       opt_misc= true;
       opt_mutex= true;
       opt_report= true;
       opt_signals= true;
       // opt_string= true;
       // opt_trace= true;          // Select separately (needs validation)
     }

     return 0;
   });

   tc.on_term([]()                  // (Unused in this sample)
   {
   });

   tc.on_main([tr](int argc, char* argv[])
   { (void)argc; (void)argv;        // (Unused arguments)
     if( opt_verbose )
       debugf("%s: %s %s\n", __FILE__, __DATE__, __TIME__);

     int error_count= 0;

     if( opt_TEST )    error_count += test_TEST();
     if( opt_case )    error_count += test_case();
     if( opt_diag )    error_count += test_diag();
     if( opt_dict )    error_count += test_dict();
     if( opt_dump )    error_count += test_dump();
     if( opt_latch )   error_count += test_Latch();
     if( opt_misc )    error_count += test_Misc();
     if( opt_mutex )   error_count += test_mutex();
     if( opt_report)   error_count += test_Reporter();
     if( opt_signals ) error_count += test_Signals();
     // if( opt_string )  error_count += test_String();
     if( opt_trace )   error_count += test_Trace();
//   if( true )        error_count += test_dirty(); // Optional bringup test

     if( opt_verbose ) {
       debugf("\n");
       tr->report_errors(error_count);
     }
     return error_count != 0;
   });

   //-------------------------------------------------------------------------
   // Run the test
   return tc.run(argc, argv);
}
