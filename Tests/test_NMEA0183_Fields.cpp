// Unit tests of the private field tools of the NMEA0183 library (__NMEA0183_GetString, __NMEA0183_GetChar): end of the field, empty fields, text longer than the buffer, no write out of the buffer.
// The library is included in this file (no TEST-SOURCES) to reach its static functions.
// Run it alone with 'python run_test.py' (this folder is self-contained), or on all the targets with Tests/Drivers/build_tests.py. The build lines below are read by both scripts (paths relative to this folder).
// TEST-INCLUDES: ..
#include "../NMEA0183.cpp"
#include <string.h>
#include "UnitTest.h"
#include "NMEA0183_TestHelpers.h"

#ifdef NMEA0183_NEED_FIELD_TOOLS

namespace NMEA0183test_Fields
{
    static const unsigned char CANARY = 0x5A;
    static const size_t GUARD = 8;

    // Call GetString on 'field' with a buffer of 'size' bytes surrounded by canaries, and check the result
    // - expectedText is the text that shall be in the buffer
    // - expectedConsumed is the number of characters the pointer shall have moved
    static void CheckGetString(const char* field, size_t size, const char* expectedText, size_t expectedConsumed, const char* name)
    {
        unsigned char Mem[GUARD + 64 + GUARD];
        memset(Mem, CANARY, sizeof(Mem));
        char* Buffer = (char*)&Mem[GUARD];
        char Source[128];
        strncpy(Source, field, sizeof(Source) - 1); Source[sizeof(Source) - 1] = '\0';
        char* pStr = &Source[0];
        __NMEA0183_GetString(&pStr, Buffer, size);
        CHECK(strcmp(Buffer, expectedText) == 0, "%s: text '%s' should be '%s'", name, Buffer, expectedText);
        CHECK((size_t)(pStr - &Source[0]) == expectedConsumed, "%s: consumed %u should be %u", name, (unsigned)(pStr - &Source[0]), (unsigned)expectedConsumed);
        bool GuardOk = true;
        for (size_t z = 0; z < GUARD; ++z) if (Mem[z] != CANARY) GuardOk = false;                       // Before the buffer
        for (size_t z = GUARD + size; z < sizeof(Mem); ++z) if (Mem[z] != CANARY) GuardOk = false;      // After the buffer (nothing written beyond 'size')
        CHECK(GuardOk, "%s: nothing shall be written out of the buffer", name);
        CHECK(Buffer[size - 1] == '\0' || strlen(Buffer) < size, "%s: the text shall be terminated inside the buffer", name);
    }

    static void TestMethod_GetString(void); static TestRegistrar _reg_TestMethod_GetString("TestMethod_GetString", TestMethod_GetString); static void TestMethod_GetString(void)
    {
        // End of the field
        CheckGetString("HELLO,NEXT*12", 16, "HELLO", 5, "end on ','");
        CheckGetString("HELLO*12",      16, "HELLO", 5, "end on '*'");
        CheckGetString("HELLO",         16, "HELLO", 5, "end on the end of the string (no delimiter)");
        CheckGetString("A,B,C*00",      16, "A",     1, "one character");
        CheckGetString("HE LLO WORLD,", 16, "HE LLO WORLD", 12, "spaces are part of the text");
        // Empty fields: the pointer shall not move
        CheckGetString(",NEXT*12", 16, "", 0, "empty field before ','");
        CheckGetString("*12",      16, "", 0, "empty field before '*'");
        CheckGetString("",         16, "", 0, "empty string");
        // Text longer than the buffer: truncated, the pointer goes after the whole field
        CheckGetString("0123456789,NEXT", 6, "01234", 10, "longer than the buffer (size 6)");
        CheckGetString("0123456789*12",   6, "01234", 10, "longer than the buffer, end on '*'");
        CheckGetString("0123456789",      6, "01234", 10, "longer than the buffer, end on the end of the string");
        CheckGetString("01234,NEXT",      6, "01234",  5, "exactly size-1 characters");
        CheckGetString("012345,NEXT",     6, "01234",  6, "exactly size characters");
        CheckGetString("0123456,NEXT",    6, "01234",  7, "size+1 characters");
        // Buffer of 1 byte: only the terminator
        CheckGetString("ABC,NEXT", 1, "", 3, "buffer of 1 byte");
        CheckGetString(",NEXT",    1, "", 0, "buffer of 1 byte, empty field");
        // Characters that look like delimiters of other kinds
        CheckGetString("A$B!C^D\\E,", 16, "A$B!C^D\\E", 9, "other special characters are text");
        // Several fields in a row
        {
            char Source[] = "AAA,BBB,,CCC*99";
            char* pStr = &Source[0];
            char Buf[8];
            __NMEA0183_GetString(&pStr, Buf, sizeof(Buf)); CHECK(strcmp(Buf, "AAA") == 0 && *pStr == ',', "row 1");
            ++pStr;
            __NMEA0183_GetString(&pStr, Buf, sizeof(Buf)); CHECK(strcmp(Buf, "BBB") == 0 && *pStr == ',', "row 2");
            ++pStr;
            __NMEA0183_GetString(&pStr, Buf, sizeof(Buf)); CHECK(strcmp(Buf, "") == 0 && *pStr == ',', "row 3 (empty)");
            ++pStr;
            __NMEA0183_GetString(&pStr, Buf, sizeof(Buf)); CHECK(strcmp(Buf, "CCC") == 0 && *pStr == '*', "row 4");
        }
        // The terminator of the string is never passed: the pointer stays on it
        {
            char Source[] = "END";
            char* pStr = &Source[0];
            char Buf[8];
            __NMEA0183_GetString(&pStr, Buf, sizeof(Buf));
            CHECK(*pStr == '\0' && pStr == &Source[3], "the pointer stays on the terminator");
            __NMEA0183_GetString(&pStr, Buf, sizeof(Buf));
            CHECK(*pStr == '\0' && pStr == &Source[3] && Buf[0] == '\0', "a second call on the terminator gives an empty text and does not move");
        }
    }

    static void TestMethod_GetChar(void); static TestRegistrar _reg_TestMethod_GetChar("TestMethod_GetChar", TestMethod_GetChar); static void TestMethod_GetChar(void)
    {
        {   char Source[] = "A,B*00"; char* pStr = &Source[0];
            CHECK(__NMEA0183_GetChar(&pStr) == 'A' && *pStr == ',', "character then ','");
            ++pStr;
            CHECK(__NMEA0183_GetChar(&pStr) == 'B' && *pStr == '*', "character then '*'"); }
        {   char Source[] = ",B"; char* pStr = &Source[0];
            CHECK(__NMEA0183_GetChar(&pStr) == ' ' && pStr == &Source[0], "empty field before ',' gives ' ' and does not move"); }
        {   char Source[] = "*00"; char* pStr = &Source[0];
            CHECK(__NMEA0183_GetChar(&pStr) == ' ' && pStr == &Source[0], "empty field before '*' gives ' ' and does not move"); }
        {   char Source[] = ""; char* pStr = &Source[0];
            CHECK(__NMEA0183_GetChar(&pStr) == ' ' && pStr == &Source[0], "end of the string gives ' ' and does not move"); }
        {   char Source[] = "AB,"; char* pStr = &Source[0];
            CHECK(__NMEA0183_GetChar(&pStr) == 'A' && *pStr == 'B', "only one character is taken"); }
    }

    // Through the public API: a text longer than the field of the structure is truncated, the other fields are decoded
    static void TestMethod_LongText(void); static TestRegistrar _reg_TestMethod_LongText("TestMethod_LongText", TestMethod_LongText); static void TestMethod_LongText(void)
    {
        auto Frame = [](const char* body) -> const char* {
            static char Out[512];
            uint8_t Crc = 0;
            for (const char* p = body; *p != '\0'; ++p) Crc ^= (uint8_t)*p;
            snprintf(Out, sizeof(Out), "$%s*%02X", body, Crc);
            return Out;
        };
        NMEA0183_DecodedData D;
        memset(&D, 0, sizeof(D));
        // ALR: <time>,<number>,<condition>,<ack>,<text>
        char Body[400];
        strcpy(Body, "GPALR,123456,001,A,V,");
        for (int z = 0; z < 150; ++z) strcat(Body, "x");
        eERRORRESULT E = NMEA0183_ProcessLine(Frame(Body), &D);
        CHECK(E == ERR_OK, "ALR with a text of 150 characters: error shall be ERR_OK (%d)", (int)E);
        CHECK(D.SentenceID == NMEA0183_ALR && D.ALR.AlarmNumber == 1 && D.ALR.Condition == 'A' && D.ALR.AckState == 'V', "ALR fields before the text are decoded");
        CHECK(strlen(D.ALR.Text) == sizeof(D.ALR.Text) - 1u, "ALR text is truncated to the size of the field (%u)", (unsigned)strlen(D.ALR.Text));
        // ALR with an empty text
        E = NMEA0183_ProcessLine(Frame("GPALR,123456,001,A,V,"), &D);
        CHECK(E == ERR_OK && D.ALR.Text[0] == '\0', "ALR with an empty text");
        // ALR with no text field and no ',' : the text field is missing
        E = NMEA0183_ProcessLine(Frame("GPALR,123456,001,A,V"), &D);
        CHECK(E != ERR_OK, "ALR without the text field is refused");
    }
}

#endif

int main(void) { return RunAllTests(); }
