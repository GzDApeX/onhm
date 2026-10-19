// ==== Init @ 1003797dc ====

/* CPageAuctionList::Init(gameswf::character*) */

void __thiscall CPageAuctionList::Init(CPageAuctionList *this,character *param_1)

{
  int iVar1;
  undefined *puVar2;
  undefined8 uVar3;
  undefined8 *puVar4;
  long *plVar5;
  int *piVar6;
  matrix *this_00;
  long lVar7;
  
  *(character **)(this + 8) = param_1;
  puVar2 = PTR_s_instance_100f7db78;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"btnHead01",
                         param_1);
  *(undefined8 *)(this + 0x260) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnHead02",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x270) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnHead03",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x280) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnHead04",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x290) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"bg01",*(character **)(this + 8));
  *(undefined8 *)(this + 0x268) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"bg02",*(character **)(this + 8));
  *(undefined8 *)(this + 0x278) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"bg03",*(character **)(this + 8));
  *(undefined8 *)(this + 0x288) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"bg04",*(character **)(this + 8));
  *(undefined8 *)(this + 0x298) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textHead01",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2a0) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textHead02",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2a8) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textHead03",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2b0) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textHead04",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2b8) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"footnote",*(character **)(this + 8)
                        );
  FUN_100379a34(this + 0x2c8,uVar3);
  FUN_100379b30(this + 0x348,*(undefined8 *)(this + 8));
  puVar4 = operator_new(0x20);
  *puVar4 = &PTR_FUN_100e90d00;
  puVar4[1] = ItemClickedCallback;
  puVar4[2] = 0;
  puVar4[3] = this;
  if (*(long **)(this + 0x610) != (long *)0x0) {
    (**(code **)(**(long **)(this + 0x610) + 8))();
  }
  *(undefined8 **)(this + 0x610) = puVar4;
  lVar7 = **(long **)(this + 0x630);
  plVar5 = *(long **)(lVar7 + 0x68);
  (**(code **)(*plVar5 + 0x260))(plVar5,this + 0x648);
  lVar7 = *(long *)(lVar7 + 0x68);
  if (*(character **)(lVar7 + 0x78) != (character *)0x0) {
    piVar6 = *(int **)(lVar7 + 0x70);
    if ((*(byte *)(piVar6 + 1) & 1) == 0) {
      iVar1 = *piVar6;
      *piVar6 = iVar1 + -1;
      if (iVar1 + -1 == 0) {
        gameswf::free_internal(piVar6,0);
      }
      *(undefined8 *)(lVar7 + 0x70) = 0;
      *(undefined8 *)(lVar7 + 0x78) = 0;
    }
    else {
      this_00 = (matrix *)gameswf::character::get_world_matrix(*(character **)(lVar7 + 0x78));
      gameswf::matrix::transform(this_00,(rect *)(this + 0x648));
    }
  }
                    /* WARNING: Could not recover jumptable at 0x000100379a30. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)this + 0xd0))(this);
  return;
}
