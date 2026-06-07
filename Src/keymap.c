#include "keymap.h"

KeyMap_t get_key(char c) {
  KeyMap_t k = {MOD_NONE, KEY_NONE};

  if (c >= 'a' && c <= 'z') {
    k.modifier = MOD_NONE;
    k.keycode = 0x04 + (c - 'a');
  }
  else if (c >= 'A' && c <= 'Z') {
    k.modifier = MOD_LSHIFT;
    k.keycode = 0x04 + (c - 'A');
  }
  else if (c >= '1' && c <= '9') {
    k.modifier = MOD_NONE;
    k.keycode = 0x1E + (c - '1');
  }
  else {
    switch (c) {
      case '0':   k.keycode = 0x27; break;
      case '\n':  k.keycode = KEY_ENTER; break;
      case '\r':  k.keycode = KEY_ENTER; break;
      case ' ':   k.keycode = KEY_SPACE; break;
      case '\t':  k.keycode = KEY_TAB; break;
      case '-':   k.keycode = 0x2D; break;
      case '=':   k.keycode = 0x2E; break;
      case '.':   k.keycode = 0x37; break;
      case '/':   k.keycode = 0x38; break;
      case '_':   k.modifier = MOD_LSHIFT; k.keycode = 0x2D; break;
      case '+':   k.modifier = MOD_LSHIFT; k.keycode = 0x2E; break;
      case '!':   k.modifier = MOD_LSHIFT; k.keycode = 0x1E; break;
      case '@':   k.modifier = MOD_LSHIFT; k.keycode = 0x1F; break;
      case '#':   k.modifier = MOD_LSHIFT; k.keycode = 0x20; break;
      case '$':   k.modifier = MOD_LSHIFT; k.keycode = 0x21; break;
      case '%':   k.modifier = MOD_LSHIFT; k.keycode = 0x22; break;
      case '^':   k.modifier = MOD_LSHIFT; k.keycode = 0x23; break;
      case '&':   k.modifier = MOD_LSHIFT; k.keycode = 0x24; break;
      case '*':   k.modifier = MOD_LSHIFT; k.keycode = 0x25; break;
      case '(':   k.modifier = MOD_LSHIFT; k.keycode = 0x26; break;
      case ')':   k.modifier = MOD_LSHIFT; k.keycode = 0x27; break;
      case ':':   k.modifier = MOD_LSHIFT; k.keycode = 0x33; break;
      case '"':   k.modifier = MOD_LSHIFT; k.keycode = 0x34; break;
      case '<':   k.modifier = MOD_LSHIFT; k.keycode = 0x36; break;
      case '>':   k.modifier = MOD_LSHIFT; k.keycode = 0x37; break;
      case '?':   k.modifier = MOD_LSHIFT; k.keycode = 0x38; break;
      /* --- punctuation needed for the PowerShell payload --- */
      case ';':  k.keycode = 0x33; break;
      case '\\': k.keycode = 0x31; break;                            /* backslash */
      case ',':  k.keycode = 0x36; break;
      case '\'': k.keycode = 0x34; break;
      default:    break;
    }
  }
  return k;
}
