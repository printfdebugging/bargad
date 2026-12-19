#ifndef ENGINE_UNICODE_H
#define ENGINE_UNICODE_H

#include "engine/types.h"

u8 unicode_UTF8Bytelen(u8 b);
u8 unicode_RuneBytelen(u32 rune);

u32 unicode_RuneCount(u8 *utf8, u32 bytelen);
u32 unicode_ByteCount(u32 *runes, u32 runelen);
u32 unicode_UTF8Decode(const u8 *utf8, u8 bytelen);

void unicode_UTF8Encode(u32 rune, u8 bytelen, u8 *utf8);
bool unicode_UTF8DecodeStream(u8 *utf8, u32 bytelen, u32 *runes, u32 runelen);
bool unicode_UTF8EncodeStream(u32 *runes, u32 runelen, u8 *utf8);
bool unicode_IsValidUTF8(u8 *utf8, u8 bytelen);
bool unicode_IsValidUTF8Stream(u8 *utf8, u32 bytelen);

#endif
