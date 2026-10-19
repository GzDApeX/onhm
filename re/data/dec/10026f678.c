// ==== StartRequestMail @ 10026f678 ====

/* DlgMailBox::StartRequestMail(unsigned long long) */

void __thiscall DlgMailBox::StartRequestMail(DlgMailBox *this,ulonglong param_1)

{
  undefined8 uVar1;
  
  uVar1 = System::CurrentTimeMillis();
  *(undefined8 *)(this + 0x348) = uVar1;
  *(ulonglong *)(this + 0xd8) = param_1;
  return;
}
