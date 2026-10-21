// ==== GetPlayerVipInfo @ 100206910 ====

/* DlgCreatePlayer::GetPlayerVipInfo(unsigned long long, unsigned int, unsigned int&) */

undefined8 __thiscall
DlgCreatePlayer::GetPlayerVipInfo
          (DlgCreatePlayer *this,ulonglong param_1,uint param_2,uint *param_3)

{
  long lVar1;
  
  lVar1 = *(long *)(this + 0x3b8);
  if ((((((lVar1 == 0) || (*(ulonglong *)(lVar1 + 8) != param_1)) &&
        ((lVar1 = *(long *)(this + 0x3c0), lVar1 == 0 || (*(ulonglong *)(lVar1 + 8) != param_1))))
       && ((lVar1 = *(long *)(this + 0x3c8), lVar1 == 0 || (*(ulonglong *)(lVar1 + 8) != param_1))))
      && ((lVar1 = *(long *)(this + 0x3d0), lVar1 == 0 || (*(ulonglong *)(lVar1 + 8) != param_1))))
     && ((lVar1 = *(long *)(this + 0x3d8), lVar1 == 0 || (*(ulonglong *)(lVar1 + 8) != param_1)))) {
    return 0;
  }
  *param_3 = *(uint *)(lVar1 + (ulong)param_2 * 4 + 0x6d8);
  return 1;
}
