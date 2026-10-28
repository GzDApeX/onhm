// ==== UpdateQuests @ 10010d938 ====

/* Hero::UpdateQuests(int) */

void __thiscall Hero::UpdateQuests(Hero *this,int param_1)

{
  int iVar1;
  long lVar2;
  long lVar3;
  
  DAT_100fe1790 = DAT_100fe1790 + param_1;
  if (999 < (int)DAT_100fe1790) {
    lVar3 = 0;
    iVar1 = (int)((ulong)((long)(int)DAT_100fe1790 * -0x10624dd3) >> 0x20);
    DAT_100fe1790 = DAT_100fe1790 % 1000;
    do {
      if (*(QuestLog **)(this + lVar3 + 0x7f98) != (QuestLog *)0x0) {
        QuestLog::TextParse(*(QuestLog **)(this + lVar3 + 0x7f98));
        lVar2 = *(long *)(this + lVar3 + 0x7f98);
        if ((((lVar2 != 0) && ((*(byte *)(lVar2 + 9) & 1) == 0)) && (*(int *)(lVar2 + 0x3b4) != 0))
           && (*(int *)(lVar2 + 0xc4) != 0)) {
          *(int *)(lVar2 + 0xc4) = *(int *)(lVar2 + 0xc4) + ((iVar1 >> 6) - (iVar1 >> 0x1f));
        }
      }
      lVar3 = lVar3 + 8;
    } while (lVar3 != 0xa0);
  }
  return;
}
