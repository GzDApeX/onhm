// ==== Init @ 10037c980 ====

/* CPageBid::Init(gameswf::character*) */

void __thiscall CPageBid::Init(CPageBid *this,character *param_1)

{
  int iVar1;
  undefined *puVar2;
  undefined8 uVar3;
  long lVar4;
  undefined8 *puVar5;
  long *plVar6;
  int *piVar7;
  matrix *this_00;
  
  *(character **)(this + 8) = param_1;
  *(uint *)(this + 300) = *(uint *)(this + 300) | 0x100;
  puVar2 = PTR_s_instance_100f7db78;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"textName",param_1
                        );
  *(undefined8 *)(this + 0x260) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textLevel",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x268) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textType",*(character **)(this + 8)
                        );
  *(undefined8 *)(this + 0x270) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textSubType",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x278) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textQuality",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x280) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textNameVal",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x288) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textTypeVal",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2a0) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textSubTypeVal",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2a8) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textQualityVal",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2b0) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"textHelp",*(character **)(this + 8)
                        );
  *(undefined8 *)(this + 0x2b8) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnName",*(character **)(this + 8))
  ;
  *(undefined8 *)(this + 0x2c0) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnLevelL",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2c8) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnLevelH",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2d0) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnType",*(character **)(this + 8))
  ;
  *(undefined8 *)(this + 0x2d8) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnSubType",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2e0) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnQuality",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2e8) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"text",*(character **)(this + 0x2c8)
                        );
  *(undefined8 *)(this + 0x290) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"text",*(character **)(this + 0x2d0)
                        );
  *(undefined8 *)(this + 0x298) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnHead01",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2f0) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnHead02",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2f8) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnHead03",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x300) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnHead04",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x308) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnHead05",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x310) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"text",*(character **)(this + 0x2f0)
                        );
  *(undefined8 *)(this + 0x318) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"text",*(character **)(this + 0x2f8)
                        );
  *(undefined8 *)(this + 800) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"text",*(character **)(this + 0x300)
                        );
  *(undefined8 *)(this + 0x328) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"text",*(character **)(this + 0x308)
                        );
  *(undefined8 *)(this + 0x330) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"text",*(character **)(this + 0x310)
                        );
  *(undefined8 *)(this + 0x338) = uVar3;
  lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"comboList01",
                         *(character **)(this + 8));
  *(long *)(this + 0x340) = lVar4;
  *(undefined1 *)(lVar4 + 0x103) = 0;
  lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"comboList02",
                         *(character **)(this + 8));
  *(long *)(this + 0x348) = lVar4;
  *(undefined1 *)(lVar4 + 0x103) = 0;
  lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"comboList03",
                         *(character **)(this + 8));
  *(long *)(this + 0x350) = lVar4;
  *(undefined1 *)(lVar4 + 0x103) = 0;
  FUN_10037cfe4(this + 0x818,*(undefined8 *)(this + 0x2e8),*(undefined8 *)(this + 0x2b0),
                *(undefined8 *)(this + 0x340),0);
  FUN_10037d214(this + 0xae8,*(undefined8 *)(this + 0x2d8),*(undefined8 *)(this + 0x2a0),
                *(undefined8 *)(this + 0x348),0);
  FUN_10037d444(this + 0xdb8,*(undefined8 *)(this + 0x2e0),*(undefined8 *)(this + 0x2a8),
                *(undefined8 *)(this + 0x350),0);
  FUN_10037d674(this + 0x818);
  FUN_10037d77c(this + 0xae8);
  if (*(uint *)(this + 0xda8) < 0xc) {
    *(uint *)(this + 0x1058) = *(uint *)(this + 0xda8);
  }
  *(undefined4 *)(this + 0x1180) = 0;
  FUN_10037d884(this + 0xdb8);
  puVar5 = operator_new(0x28);
  *puVar5 = &PTR_FUN_100e916b8;
  puVar5[1] = PopupComboBoxCallback;
  puVar5[2] = 0;
  puVar5[3] = this;
  *(undefined4 *)(puVar5 + 4) = 2;
  if (*(long **)(this + 0xae0) != (long *)0x0) {
    (**(code **)(**(long **)(this + 0xae0) + 8))();
  }
  *(undefined8 **)(this + 0xae0) = puVar5;
  puVar5 = operator_new(0x28);
  *puVar5 = &PTR_FUN_100e916b8;
  puVar5[1] = PopupComboBoxCallback;
  puVar5[2] = 0;
  puVar5[3] = this;
  *(undefined4 *)(puVar5 + 4) = 0;
  if (*(long **)(this + 0xdb0) != (long *)0x0) {
    (**(code **)(**(long **)(this + 0xdb0) + 8))();
  }
  *(undefined8 **)(this + 0xdb0) = puVar5;
  puVar5 = operator_new(0x28);
  *puVar5 = &PTR_FUN_100e916b8;
  puVar5[1] = PopupComboBoxCallback;
  puVar5[2] = 0;
  puVar5[3] = this;
  *(undefined4 *)(puVar5 + 4) = 1;
  if (*(long **)(this + 0x1188) != (long *)0x0) {
    (**(code **)(**(long **)(this + 0x1188) + 8))();
  }
  *(undefined8 **)(this + 0x1188) = puVar5;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"footnote",*(character **)(this + 8)
                        );
  FUN_100379a34(this + 0x360,uVar3);
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"button01",*(character **)(this + 8)
                        );
  FUN_100204834(this + 0x3e0,uVar3);
  *(undefined1 *)(*(long *)(this + 0x3f0) + 0x103) = 1;
  *(undefined1 *)(*(long *)(this + 0x3f8) + 0x103) = 1;
  *(undefined1 *)(*(long *)(this + 0x400) + 0x103) = 0;
  *(undefined1 *)(*(long *)(this + 0x408) + 0x103) = 0;
  this[0x430] = (CPageBid)0x1;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"button02",*(character **)(this + 8)
                        );
  FUN_100204834(this + 0x448,uVar3);
  *(undefined1 *)(*(long *)(this + 0x458) + 0x103) = 1;
  *(undefined1 *)(*(long *)(this + 0x460) + 0x103) = 1;
  *(undefined1 *)(*(long *)(this + 0x468) + 0x103) = 0;
  *(undefined1 *)(*(long *)(this + 0x470) + 0x103) = 0;
  this[0x498] = (CPageBid)0x1;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"listView",*(character **)(this + 8)
                        );
  FUN_10037db38(this + 0x4b0,uVar3);
  puVar5 = operator_new(0x20);
  *puVar5 = &PTR_FUN_100e91850;
  puVar5[1] = ItemClickedCallback;
  puVar5[2] = 0;
  puVar5[3] = this;
  if (*(long **)(this + 0x778) != (long *)0x0) {
    (**(code **)(**(long **)(this + 0x778) + 8))();
  }
  *(undefined8 **)(this + 0x778) = puVar5;
  lVar4 = **(long **)(this + 0x798);
  plVar6 = *(long **)(lVar4 + 0x68);
  (**(code **)(*plVar6 + 0x260))(plVar6,this + 0x7b0);
  lVar4 = *(long *)(lVar4 + 0x68);
  if (*(character **)(lVar4 + 0x78) != (character *)0x0) {
    piVar7 = *(int **)(lVar4 + 0x70);
    if ((*(byte *)(piVar7 + 1) & 1) == 0) {
      iVar1 = *piVar7;
      *piVar7 = iVar1 + -1;
      if (iVar1 + -1 == 0) {
        gameswf::free_internal(piVar7,0);
      }
      *(undefined8 *)(lVar4 + 0x70) = 0;
      *(undefined8 *)(lVar4 + 0x78) = 0;
    }
    else {
      this_00 = (matrix *)gameswf::character::get_world_matrix(*(character **)(lVar4 + 0x78));
      gameswf::matrix::transform(this_00,(rect *)(this + 0x7b0));
    }
  }
  (**(code **)(*(long *)this + 0xd0))(this);
  _ShowQueryCondition(this);
  *(undefined8 *)(this + 0x1198) = 0;
  *(undefined4 *)(this + 0x11a0) = 0;
  return;
}
