// ==== OnOtherClickCallBack @ 100334268 ====

/* Guild_UI::gud_TextEditButton::OnOtherClickCallBack(void*) */

void Guild_UI::gud_TextEditButton::OnOtherClickCallBack(void *param_1)

{
  int iVar1;
  char *pcVar2;
  
  iVar1 = CCustomControl::IsActive(*(CCustomControl **)((long)param_1 + 0x38));
  if (iVar1 != 0) {
    CCustomControl::ResignFirstResponderInMainThread();
    (**(code **)(**(long **)((long)param_1 + 0x38) + 8))();
    pcVar2 = (char *)((long)param_1 + 0x40);
    std::string::assign(pcVar2);
    if (*(char *)((long)param_1 + 0x57) < '\0') {
      pcVar2 = *(char **)pcVar2;
    }
    BaseMenu::SetSWFTextLengthProtect
              (*(BaseMenu **)((long)param_1 + 0x20),*(undefined8 *)((long)param_1 + 0x28),pcVar2,0,
               *(undefined4 *)((long)param_1 + 0x58));
    CCustomControl::SetActive(*(CCustomControl **)((long)param_1 + 0x38),false);
    *(undefined1 *)((long)param_1 + 0x5c) = 0;
  }
  return;
}
