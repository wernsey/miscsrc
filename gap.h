/**
 * gap.h
 * =====
 * 
 * A Gap buffer implementation for implementing text editor widgets.
 * 
 * - [Gap buffer](https://en.wikipedia.org/wiki/Gap_buffer) on Wikipedia
 * - [Generic Gap Buffer](https://web.archive.org/web/20120409021747if_/http://www.codeproject.com/Articles/20910/Generic-Gap-Buffer) 
 *   (archive link) old, but had some nice pictures
 *
 * > [!WARNING]
 * > Unfortunately it only supports ASCII at the moment.
 * 
 * License
 * -------
 *
 *     Author: Werner Stoop
 *     This software is provided under the terms of the unlicense.
 *     See http://unlicense.org/ for more details.
 *
 * API
 * ---
 */

#ifndef GAP_H
#define GAP_H

typedef struct GapBuffer GapBuffer;

/**
 * ### `GapBuffer *gb_create()`
 *
 * Creates a new `GapBuffer` object containing an empty string.
 *
 * The returned object should be freed after use with 
 * [`gb_free()`](#void-gb_freegapbuffer-g)
 */
GapBuffer *gb_create();

/**
 * ### `GapBuffer *gb_make(const char *s)`
 * 
 * Creates a `GapBuffer` object and populates it with the string `s`.
 * The "cursor" is placed at the end of the string.
 * 
 * The returned object should be freed after use with 
 * [`gb_free()`](#void-gb_freegapbuffer-g)
 */
GapBuffer *gb_make(const char *s);

/**
 * ### `void gb_free(GapBuffer *g)`
 * 
 * Releases the `GapBuffer` object.
 */
void gb_free(GapBuffer *g);


/**
 * ### `int gb_insert(GapBuffer *g, char c)`
 * 
 * Inserts the character `c` at the current cursor position in 
 * the gap buffer.
 * 
 * Returns 1 on success, 0 on failure.
 * 
 * > [!NOTE]
 * > In all of these cases, _failure_ means the buffer couldn't be
 * > grown. That is to say, the internal `realloc()` call failed.
 */
int gb_insert(GapBuffer *g, char c);

/**
 * ### `int gb_insert_str(GapBuffer *g, const char *s)`
 * 
 * Inserts the string `s` at the current cursor position in the
 * gap buffer.
 * 
 * Returns 1 on success, 0 on failure.
 */
int gb_insert_str(GapBuffer *g, const char *s);

/**
 * ### `void gb_backspace(GapBuffer *g)`
 * 
 * Deletes the character before the cursor, as if the "backspace"
 * key on the keyboard has been pressed.
 */
void gb_backspace(GapBuffer *g);

/**
 * ### `void gb_delete(GapBuffer *g)`
 * 
 * Deletes the character under the cursor, as if the "delete"
 * key on the keyboard has been pressed.
 */
void gb_delete(GapBuffer *g);

/**
 * ### `void gb_left(GapBuffer *g)`
 * 
 * Moves the cursor left one character.
 */
void gb_left(GapBuffer *g);

/**
 * ### `void gb_right(GapBuffer *g)`
 * 
 * Moves the cursor right one character.
 */
void gb_right(GapBuffer *g);

/**
 * ### `void gb_up(GapBuffer *g)`
 * 
 * Moves the cursor up one line.
 */
void gb_up(GapBuffer *g);

/**
 * ### `void gb_down(GapBuffer *g)`
 * 
 * Moves the cursor down one line.
 */
void gb_down(GapBuffer *g);

/**
 * ### `void gb_up_n(GapBuffer *g, unsigned int n)`
 * 
 * Moves the cursor up `n` lines, for implementing "Page Up" functionality
 */
void gb_up_n(GapBuffer *g, unsigned int n);

/**
 * ### `void gb_down_n(GapBuffer *g, unsigned int n)`
 * 
 * Moves the cursor down `n` lines, for implementing "Page Down" functionality
 */
void gb_down_n(GapBuffer *g, unsigned int n);

/**
 * ### `void gb_home(GapBuffer *g)`
 * 
 * Moves the cursor to the start of the current line.
 */
void gb_home(GapBuffer *g);

/**
 * ### `void gb_end(GapBuffer *g)`
 * 
 * Moves the cursor to the end of the current line.
 */
void gb_end(GapBuffer *g);

/**
 * ### `void gb_set_cursor(GapBuffer *g, unsigned int pos)`
 * 
 * Set the cursor to a specific position in the text.
 */
void gb_set_cursor(GapBuffer *g, unsigned int pos);

/**
 * ### `unsigned int gb_get_cursor(GapBuffer *g)`
 * 
 * Retrieves the current cursor position.
 */
unsigned int gb_get_cursor(GapBuffer *g);

/**
 * ### `unsigned int gb_get_column(GapBuffer *g)`
 * 
 * Gets the column where the cursor is located.
 * Columns are numbered from 0.
 */
unsigned int gb_get_column(GapBuffer *g);

/**
 * ### `unsigned int gb_get_line(GapBuffer *g)`
 * 
 * Get the line number where the cursor is located.
 * Lines are numbered from 0.
 */
unsigned int gb_get_line(GapBuffer *g);

/**
 * ### `unsigned int gb_lines(GapBuffer *g)`
 * 
 * Gets the number of lines in the buffer.
 */
unsigned int gb_lines(GapBuffer *g);

/**
 * ### `unsigned int gb_start_of_line(GapBuffer *g, int line)`
 * 
 * Get the position of the start of the current line.
 */
unsigned int gb_start_of_line(GapBuffer *g, int line);

/**
 * ### `unsigned int gb_line_len(GapBuffer *g, int line)`
 * 
 * Gets the length of the specific line.
 */
unsigned int gb_line_len(GapBuffer *g, int line);

/**
 * ### `void gb_bof(GapBuffer *g)`
 * 
 * Moves the cursor to the beginning of the buffer.
 * 
 * _bof_: "beginning of file"
 */
void gb_bof(GapBuffer *g);

/**
 * ### `void gb_eof(GapBuffer *g)`
 * 
 * Moves the cursor to the end of the buffer.
 * 
 * _eof_: "end of file"
 */
void gb_eof(GapBuffer *g);

/**
 * ### `const char *gb_text(GapBuffer *g)`
 * 
 * Gets the text in the buffer.
 * 
 * It moves the cursor to the end of the buffer, so you might
 * want to use [`gb_get_cursor()`](#unsigned-int-gb_get_cursorgapbuffer-g)
 * to save the cursor position before calling, then use
 * [`gb_set_cursor()`](#void-gb_set_cursorgapbuffer-g-unsigned-int-pos)
 * to restore it afterwards.
 */
const char *gb_text(GapBuffer *g);

/**
 * ### `unsigned int gb_strlen(GapBuffer *g)`
 * 
 * Gets the length of the string in the buffer.
 */
unsigned int gb_strlen(GapBuffer *g);

/**
 * ### `char gb_char(GapBuffer *g, unsigned int i)`
 * 
 * Returns the character at position `i` in the buffer.
 */
char gb_char(GapBuffer *g, unsigned int i);

#endif // GAP_H