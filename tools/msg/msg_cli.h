/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *  SLES-00975 (Leon), SLES-10975 (Claire)
 *  SLES-00974 (Leon), SLES-10974 (Claire)
 *  SLES-00973 (Leon), SLES-10973 (Claire)
 *
 *  tools\msg\msg_cli.h
 */

/*
    The text file of a message file, and the command line tool.

    A text file holds sections "[table entry]" with the tagged text of the message and, where the string
    has bytes after its terminator, "[table entry tail]". Lines starting with '#' are comments; the line
    breaks inside a section are ignored. The comment "# file <name>" names the file it was written from.
*/

#ifndef MSG_CLI_H
#define MSG_CLI_H

#include "msg_core.h"

/*
    writes the text file of a message file

    f        message file
    stage    font stage 1..7; 0 takes the stage of the file
    out      receives the text
 */
void msg_dump(const MsgFile* f, int stage, MsgBuf* out);

/*
    reads the name in the "# file" comment above the first section of text

    text     text file
    name     receives the name
    cap      size of name
    returns  1 when the comment exists, 0 when there is none
 */
int msg_text_source(const char* text, char* name, int cap);

/*
    applies the sections of a text file to a message file; changed messages are checked with msg_validate
    and msg_check_entry, and every string a section names is marked named

    f        message file to edit
    text     text file
    stage    font stage 1..7; 0 takes the stage of the file
    warn     receives the warnings of msg_layout_check, may be NULL
    changed  receives the number of strings that differ from before
    err      receives the error text (MSG_ERR bytes)
    returns  1 on success
 */
int msg_apply(MsgFile* f, const char* text, int stage, MsgBuf* warn, int* changed, char* err);

/*
    runs the command line tool

    argc     argument count
    argv     arguments
    returns  exit code: 0 success, 1 input or check failed, 2 usage error
 */
int msg_cli_main(int argc, char** argv);

#endif      // MSG_CLI_H
