// ==== MessageInputCallback @ 10021b20c ====

/* DlgFriendList::MessageInputCallback(void*) */

void __thiscall DlgFriendList::MessageInputCallback(DlgFriendList *this,void *param_1)

{
  DlgFriendList *pDVar1;
  
  if (param_1 != (void *)0x0) {
    pDVar1 = this + 0x3b0;
    std::string::assign((char *)pDVar1);
    if ((char)this[0x3c7] < '\0') {
      pDVar1 = *(DlgFriendList **)pDVar1;
    }
    BaseMenu::SetSWFTextLengthProtect
              ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x290),
               pDVar1,DAT_100fe7630,1);
    return;
  }
  return;
}
