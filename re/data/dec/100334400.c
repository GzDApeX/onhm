// ==== Update @ 100334400 ====

/* Guild_UI::gud_TextEditButton::Update() */

undefined8 __thiscall Guild_UI::gud_TextEditButton::Update(gud_TextEditButton *this)

{
  undefined8 uVar1;
  gud_TextEditButton *pgVar2;
  
  if (this[0x5c] == (gud_TextEditButton)0x1) {
    uVar1 = CCustomControl::IsActive(*(CCustomControl **)(this + 0x38));
    if ((int)uVar1 != 0) {
      if (*(char *)((long)*(long **)(this + 0x38) + 0x3a) == '\x01') {
        (**(code **)(**(long **)(this + 0x38) + 8))();
        pgVar2 = this + 0x40;
        std::string::assign((char *)pgVar2);
        if ((char)this[0x57] < '\0') {
          pgVar2 = *(gud_TextEditButton **)pgVar2;
        }
        BaseMenu::SetSWFTextLengthProtect
                  (*(BaseMenu **)(this + 0x20),*(undefined8 *)(this + 0x28),pgVar2,0,
                   *(undefined4 *)(this + 0x58));
        CCustomControl::SetActive(*(CCustomControl **)(this + 0x38),false);
        *(undefined1 *)(*(long *)(this + 0x38) + 0x3a) = 0;
        this[0x5c] = (gud_TextEditButton)0x0;
        uVar1 = 1;
      }
      else {
        uVar1 = 0;
      }
    }
    return uVar1;
  }
  return 0;
}
