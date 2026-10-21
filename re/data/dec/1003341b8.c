// ==== GetText @ 1003341b8 ====

/* Guild_UI::gud_TextEditButton::GetText() */

gud_TextEditButton * __thiscall Guild_UI::gud_TextEditButton::GetText(gud_TextEditButton *this)

{
  if (-1 < (char)this[0x57]) {
    return this + 0x40;
  }
  return *(gud_TextEditButton **)(this + 0x40);
}
