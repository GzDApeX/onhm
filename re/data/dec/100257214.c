// ==== ShowServerButton @ 100257214 ====

/* DlgLogin::ShowServerButton() */

void __thiscall DlgLogin::ShowServerButton(DlgLogin *this)

{
  bool bVar1;
  
  if (_g_use_default_server == '\x01') {
    _g_use_default_server = '\0';
  }
  bVar1 = (bool)WebSession::IsUnifiedCTotalTarget();
  ButtonUnit::SetVisable((ButtonUnit *)(this + 0x380),bVar1);
  return;
}
