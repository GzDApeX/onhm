// ==== RefreshPersonalEntry @ 10025ce00 ====

/* DlgLoot::RefreshPersonalEntry() */

void __thiscall DlgLoot::RefreshPersonalEntry(DlgLoot *this)

{
  int iVar1;
  undefined8 *puVar2;
  char cVar3;
  int iVar4;
  character *pcVar5;
  long lVar6;
  long lVar7;
  undefined8 uVar8;
  long *plVar9;
  undefined2 local_68 [4];
  undefined1 local_60;
  undefined1 local_50 [8];
  int iStack_48;
  undefined8 *local_40;
  uint local_38;
  
  pcVar5 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"btnPersonalLoot",
                          *(character **)(this + 8));
  if (pcVar5 != (character *)0x0) {
    lVar6 = PersonalLoot::Find(*(ulonglong *)(this + 0xd8));
    iVar4 = PersonalLoot::KeepPublic(*(ulonglong *)(this + 0xd8));
    if ((iVar4 == 0 || lVar6 == 0) || (*(char *)(lVar6 + 0x23) != '\x01')) {
      pcVar5[0x103] = (character)0x0;
      LayoutPersonalEntry(this,false);
      return;
    }
    cVar3 = *(char *)(lVar6 + 0x21);
    pcVar5[0x103] = (character)(cVar3 == '\x01');
    LayoutPersonalEntry(this,cVar3 == '\x01');
    if (cVar3 == '\x01') {
      lVar7 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"btnPick.text",pcVar5);
      iVar4 = 0x2132;
      if (*(char *)(lVar6 + 0x20) != '\x02') {
        iVar4 = 0x2130;
      }
      iVar1 = 0x2131;
      if (*(char *)(lVar6 + 0x20) != '\x01') {
        iVar1 = iVar4;
      }
      uVar8 = CStringManager::GetString(iVar1);
      if (lVar7 != 0) {
        BaseMenu::SetSWFText
                  ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),lVar7,uVar8,0xff000000,0,0);
      }
      plVar9 = (long *)RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"btnPick",pcVar5
                                     );
      if (plVar9 != (long *)0x0) {
        local_50._0_2_ = 1;
        gameswf::tu_string::resize((tu_string *)local_50,7);
        puVar2 = local_40;
        if (local_50[0] != (tu_string)0xff) {
          puVar2 = (undefined8 *)(local_50 + 1);
        }
        *puVar2 = 0x64656c62616e65;
        local_38 = local_38 & 0xfe000000 | 0xffffff;
        local_60 = *(char *)(lVar6 + 0x20) == '\x01';
        local_68[0] = 0x100;
        (**(code **)(*plVar9 + 0x38))(plVar9,local_50,local_68);
        gameswf::as_value::drop_refs((as_value *)local_68);
        if (local_50[0] == (tu_string)0xff) {
          gameswf::free_internal(local_40,(long)iStack_48);
        }
      }
    }
  }
  return;
}
