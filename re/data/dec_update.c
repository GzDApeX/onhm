// ==== Update @ 1003c91b8 ====

/* ApplicationImpl::Update() */

void __thiscall ApplicationImpl::Update(ApplicationImpl *this)

{
  uint uVar1;
  undefined4 uVar2;
  undefined *puVar3;
  long *plVar4;
  int iVar5;
  GameResMgr *pGVar6;
  ulong uVar7;
  IDevice *pIVar8;
  Game *this_00;
  undefined4 uVar9;
  long lVar10;
  long *plVar11;
  IVideoDriver *pIVar12;
  double dVar13;
  undefined8 local_68;
  undefined4 local_60;
  undefined4 uStack_5c;
  undefined8 local_58;
  undefined8 local_50;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  iVar5 = *(int *)(this + 0x3c);
  if (iVar5 < 3) {
    if (iVar5 == 0) {
      uVar9 = 3;
      if (_g_onhmModernLandscape == 0) {
        uVar9 = 1;
      }
      *(undefined4 *)(this + 0x3c) = uVar9;
      _s_totalTime = 0;
    }
    else if (iVar5 == 1) {
      iVar5 = System::CurrentTimeMillis();
      uVar1 = iVar5 - _s_lastTime & (iVar5 - _s_lastTime >> 0x1f ^ 0xffffffffU);
      if (0x95 < (int)uVar1) {
        uVar1 = 0x96;
      }
      _s_totalTime = uVar1 + _s_totalTime;
      _s_lastTime = iVar5;
      uVar7 = MusicLibrary::QueryPlayingFinish
                        (*(MusicLibrary **)PTR_s_instance_100f7da98,(bool *)&_g_iPodStateBeforeMovie
                        );
      if (((uVar7 & 1) != 0) || (1000 < _s_totalTime)) {
        if (_s_totalTime < 0x3e9) {
          if (_g_iPodStateBeforeMovie == '\x01') {
            MusicLibrary::Pause();
          }
        }
        else {
          _g_iPodSupport = '\0';
        }
        *(undefined4 *)(this + 0x3c) = 3;
        _s_totalTime = 0;
      }
      VoxSoundManager::Update((int)*(undefined8 *)PTR_s_instance_100f7db28);
    }
    else if (iVar5 == 2) {
      iVar5 = System::CurrentTimeMillis();
      uVar1 = iVar5 - _s_lastTime & (iVar5 - _s_lastTime >> 0x1f ^ 0xffffffffU);
      if (0x95 < (int)uVar1) {
        uVar1 = 0x96;
      }
      _s_totalTime = uVar1 + _s_totalTime;
      _s_lastTime = iVar5;
      if ((_s_hasOpenResPack & 1) == 0) {
        pGVar6 = operator_new(0x940);
        GameResMgr::GameResMgr(pGVar6);
        if (_g_onhmModernLandscape == 1) {
          GameResMgr::Init_Splash_Resource(*(GameResMgr **)PTR_s_instance_100f7da40,_s_irrDevice);
        }
        GameResMgr::Create_Res_Bin_Reader(*(GameResMgr **)PTR_s_instance_100f7da40,_s_irrDevice);
        _s_hasOpenResPack = 1;
      }
      *(undefined4 *)(this + 0x3c) = 3;
      _s_totalTime = 0;
    }
    goto LAB_1003c9a24;
  }
  if (4 < iVar5) {
    if (iVar5 == 5) {
      plVar11 = *(long **)(_s_irrDevice + 0x20);
      if ((_s_hasRenderSplash & 1) == 0) {
        if ((_m_bIsAppPaused & 1) == 0) {
          (**(code **)(*plVar11 + 0x148))(plVar11,0);
          _s_hasRenderSplash = 1;
        }
        goto LAB_1003c9a24;
      }
      if (_s_splashTexture != (long *)0x0) {
        FUN_1000889fc(plVar11[0x29],&_s_splashTexture);
        plVar4 = _s_splashTexture;
        _s_splashTexture = (long *)0x0;
        if ((plVar4 != (long *)0x0) &&
           (iVar5 = (int)plVar4[1] + -1, *(int *)(plVar4 + 1) = iVar5, iVar5 == 0)) {
          (**(code **)(*plVar4 + 0x10))(plVar4);
          (**(code **)(*plVar4 + 8))(plVar4);
        }
        (**(code **)(*plVar11 + 0x158))(plVar11);
      }
      pIVar8 = (IDevice *)ApplicationImplBase::GetIrrDevice((ApplicationImplBase *)this);
      Game::InitStatic(pIVar8);
      this[0x30] = (ApplicationImpl)0x1;
      this_00 = operator_new(0x348);
      Game::Game(this_00,(ApplicationImplBase *)this,*(Display **)(this + 0x18));
      *(Game **)(this + 0x28) = this_00;
      Application::Init((Application *)this_00);
      *(undefined4 *)(this + 0x3c) = 6;
      DisplayIndicator(false,false);
      if (this[0x40] == (ApplicationImpl)0x1) {
        this[0x40] = (ApplicationImpl)0x0;
        ChangeStatusBarOrientation((bool)_gll_isLandscapeRight);
        uVar9 = 3;
        if (_gll_isLandscapeRight == '\0') {
          uVar9 = 1;
        }
        uVar2 = 0;
        if (_g_onhmModernLandscape == 0) {
          uVar2 = uVar9;
        }
        glitch::video::IVideoDriver::setOrientation
                  (*(IVideoDriver **)(*(long *)(*(long *)(this + 0x18) + 0x28) + 0x20),uVar2);
        if ((_g_iPodSupport == '\x01') && (*(long *)PTR_s_instance_100f7da98 != 0)) {
          MusicLibrary::UpdateMusicLibraryLabelOrientation();
          MusicLibrary::UpdateMusicLibraryTableOrientation();
        }
      }
      if (_g_iPodStateBeforeMovie == '\x01') {
        iVar5 = LGM::GetLocalConfig("sound_bgm",(char *)&local_58);
        if ((iVar5 == 0) || (dVar13 = _atof((char *)&local_58), (float)dVar13 <= 5.0)) {
          MusicLibrary::Play();
        }
        else {
          MusicLibrary::Stop();
        }
      }
    }
    else if (iVar5 != 6) goto LAB_1003c9a24;
    Display::Update(*(Display **)(this + 0x18));
    Application::Update(*(Application **)(this + 0x28));
    lVar10 = *(long *)(this + 0x28);
    if ((lVar10 != 0) && (*(char *)(lVar10 + 0x10) == '\x01')) {
      this[0x25] = (ApplicationImpl)0x1;
    }
    goto LAB_1003c9a24;
  }
  if (iVar5 == 3) {
    DisplayLogo(true);
    DisplayIndicator(true,false);
    if ((_s_hasOpenResPack & 1) == 0) {
      pGVar6 = operator_new(0x940);
      GameResMgr::GameResMgr(pGVar6);
      puVar3 = PTR_s_instance_100f7da40;
      if (_g_onhmModernLandscape == 1) {
        GameResMgr::Init_Splash_Resource(*(GameResMgr **)PTR_s_instance_100f7da40,_s_irrDevice);
      }
      GameResMgr::Create_Res_Bin_Reader(*(GameResMgr **)puVar3,_s_irrDevice);
      _s_hasOpenResPack = 1;
      if ((_g_onhmModernLandscape & 1) == 0) {
        (**(code **)(*(long *)_s_irrDevice + 0x20))(_s_irrDevice,3000,0);
      }
    }
    DisplayLogo(false);
    DisplayIndicator(false,false);
    *(undefined4 *)(this + 0x3c) = 4;
    uVar7 = _IsDevice_iPad();
    if ((uVar7 & 1) == 0) {
      EnableRotateDevice(true);
    }
    SetOrientation(SUB81(this,0));
    if (this[0x40] == (ApplicationImpl)0x1) {
      this[0x40] = (ApplicationImpl)0x0;
      ChangeStatusBarOrientation((bool)_gll_isLandscapeRight);
      uVar9 = 3;
      if (_gll_isLandscapeRight == '\0') {
        uVar9 = 1;
      }
      uVar2 = 0;
      if (_g_onhmModernLandscape == 0) {
        uVar2 = uVar9;
      }
      glitch::video::IVideoDriver::setOrientation
                (*(IVideoDriver **)(*(long *)(*(long *)(this + 0x18) + 0x28) + 0x20),uVar2);
      if ((_g_iPodSupport == '\x01') && (*(long *)PTR_s_instance_100f7da98 != 0)) {
        MusicLibrary::UpdateMusicLibraryLabelOrientation();
        MusicLibrary::UpdateMusicLibraryTableOrientation();
      }
    }
    goto LAB_1003c9a24;
  }
  if (iVar5 != 4) goto LAB_1003c9a24;
  InitRelatedToDevice();
  LGM::_LoadLocalConfig();
  UserSettings::LoadOrMigrateLegacyConfig();
  if ((_g_multiLang & 1) == 0) {
    _g_gotProperLang = 1;
  }
  else {
    iVar5 = LGM::GetLocalConfig("language",(char *)&local_58);
    if (iVar5 != 0) {
      iVar5 = _strcmp("en",(char *)&local_58);
      if (iVar5 == 0) {
        _s_deviceLang = 0;
      }
      else {
        iVar5 = _strcmp("fr",(char *)&local_58);
        if (iVar5 == 0) {
          _s_deviceLang = 1;
        }
        else {
          iVar5 = _strcmp("de",(char *)&local_58);
          if (iVar5 == 0) {
            _s_deviceLang = 2;
          }
          else {
            iVar5 = _strcmp("it",(char *)&local_58);
            if (iVar5 == 0) {
              _s_deviceLang = 3;
            }
            else {
              iVar5 = _strcmp("es",(char *)&local_58);
              if (iVar5 == 0) {
                _s_deviceLang = 4;
              }
              else {
                iVar5 = _strcmp("pt-BR",(char *)&local_58);
                if (iVar5 == 0) {
                  _s_deviceLang = 5;
                }
                else {
                  iVar5 = _strcmp("ja",(char *)&local_58);
                  if (iVar5 == 0) {
                    _s_deviceLang = 6;
                  }
                  else {
                    iVar5 = _strcmp("ko",(char *)&local_58);
                    if (iVar5 == 0) {
                      _s_deviceLang = 7;
                    }
                    else {
                      iVar5 = _strcmp("zh-Hans",(char *)&local_58);
                      if (iVar5 == 0) {
                        _s_deviceLang = 8;
                      }
                      else {
                        iVar5 = _strcmp("ru",(char *)&local_58);
                        if (iVar5 == 0) {
                          _s_deviceLang = 9;
                        }
                        else {
                          iVar5 = _strcmp("tr",(char *)&local_58);
                          if (iVar5 == 0) {
                            _s_deviceLang = 10;
                          }
                          else {
                            iVar5 = _strcmp("ar",(char *)&local_58);
                            if (iVar5 != 0) goto LAB_1003c98a0;
                            _s_deviceLang = 0xb;
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
      _g_gotProperLang = 1;
    }
  }
LAB_1003c98a0:
  *(undefined4 *)(this + 0x3c) = 5;
  if ((_s_splashTexture != (long *)0x0) ||
     (DlgSplash::GetSplashTexture(&_s_splashTexture,_s_deviceLang), _s_splashTexture != (long *)0x0)
     ) {
    pIVar12 = *(IVideoDriver **)(_s_irrDevice + 0x20);
    Display::BeginRender(*(Display **)(this + 0x18),1,1,0xff000000);
    (**(code **)(*(long *)pIVar12 + 0x28))(pIVar12);
    local_58 = 0x100000001;
    local_50 = CONCAT44(_SCREEN_HEIGHT,_SCREEN_WIDTH);
    iVar5 = _IsDevice_iPad();
    if (iVar5 == 0) {
      uVar7 = DAT_100d16838;
      if ((((_g_bIsIphone5 & 1) != 0) || ((_g_bIsIPod5 & 1) != 0)) || ((_g_bIsIphone5S & 1) != 0))
      goto LAB_1003c99c0;
    }
    else {
      uVar7 = DAT_100d16838 ^
              (DAT_100d16838 ^ DAT_100d16840) &
              CONCAT44(-(uint)((int)((uint)(4.0 < _scaling_X) << 0x1f) < 0),
                       -(uint)((int)((uint)(4.0 < _scaling_X) << 0x1f) < 0));
LAB_1003c99c0:
      local_58 = 0x100000001;
      local_50 = uVar7;
    }
    local_68 = 0;
    local_60 = _SCREEN_WIDTH;
    uStack_5c = _SCREEN_HEIGHT;
    glitch::video::C2DDriver::draw2DImage
              (pIVar12,(intrusive_ptr *)&_s_splashTexture,(rect *)&local_68,(rect *)&local_58,
               (rect *)0x0,(SColor *)0x0,false);
    (**(code **)(*(long *)pIVar12 + 0x30))(pIVar12);
    (**(code **)(*(long *)pIVar12 + 0x20))(pIVar12);
  }
  DisplayIndicator(true,false);
LAB_1003c9a24:
  if (*(WSDuoGamer **)(this + 0x48) != (WSDuoGamer *)0x0) {
    WSDuoGamer::update(*(WSDuoGamer **)(this + 0x48));
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== Create_Res_Bin_Reader @ 1000e984c ====

/* GameResMgr::Create_Res_Bin_Reader(glitch::IDevice*) */

undefined8 __thiscall GameResMgr::Create_Res_Bin_Reader(GameResMgr *this,IDevice *param_1)

{
  int iVar1;
  CPackReader *pCVar2;
  CMTFileSystem *pCVar3;
  
  _pthread_mutex_lock((pthread_mutex_t *)(this + 0x900));
  pCVar3 = *(CMTFileSystem **)(param_1 + 0x68);
  AddResPatchToFileSystem(pCVar3);
  iVar1 = (**(code **)(*(long *)pCVar3 + 0x88))(pCVar3,"UI.bin");
  if (iVar1 != 0) {
    pCVar2 = operator_new(0x80);
    glitch::io::CPackReader::CPackReader(pCVar2,"UI.bin",true,false);
    (**(code **)(*(long *)pCVar3 + 0xf0))(pCVar3,pCVar2,0,1);
    iVar1 = *(int *)(pCVar2 + 8);
    *(int *)(pCVar2 + 8) = iVar1 + -1;
    if (iVar1 + -1 == 0) {
      (**(code **)(*(long *)pCVar2 + 0x10))(pCVar2);
      (**(code **)(*(long *)pCVar2 + 8))(pCVar2);
    }
  }
  iVar1 = (**(code **)(*(long *)pCVar3 + 0x88))(pCVar3,"string.bin");
  if (iVar1 != 0) {
    pCVar2 = operator_new(0x80);
    glitch::io::CPackReader::CPackReader(pCVar2,"string.bin",true,false);
    (**(code **)(*(long *)pCVar3 + 0xf0))(pCVar3,pCVar2,0,1);
    iVar1 = *(int *)(pCVar2 + 8);
    *(int *)(pCVar2 + 8) = iVar1 + -1;
    if (iVar1 + -1 == 0) {
      (**(code **)(*(long *)pCVar2 + 0x10))(pCVar2);
      (**(code **)(*(long *)pCVar2 + 8))(pCVar2);
    }
  }
  iVar1 = (**(code **)(*(long *)pCVar3 + 0x88))(pCVar3,"icons_patch.bin");
  if (iVar1 != 0) {
    pCVar2 = operator_new(0x80);
    glitch::io::CPackReader::CPackReader(pCVar2,"icons_patch.bin",true,false);
    (**(code **)(*(long *)pCVar3 + 0xf0))(pCVar3,pCVar2,0,1);
    iVar1 = *(int *)(pCVar2 + 8);
    *(int *)(pCVar2 + 8) = iVar1 + -1;
    if (iVar1 + -1 == 0) {
      (**(code **)(*(long *)pCVar2 + 0x10))(pCVar2);
      (**(code **)(*(long *)pCVar2 + 8))(pCVar2);
    }
  }
  iVar1 = (**(code **)(*(long *)pCVar3 + 0x88))(pCVar3,"icons.bin");
  if (iVar1 != 0) {
    pCVar2 = operator_new(0x80);
    glitch::io::CPackReader::CPackReader(pCVar2,"icons.bin",true,false);
    (**(code **)(*(long *)pCVar3 + 0xf0))(pCVar3,pCVar2,0,1);
    iVar1 = *(int *)(pCVar2 + 8);
    *(int *)(pCVar2 + 8) = iVar1 + -1;
    if (iVar1 + -1 == 0) {
      (**(code **)(*(long *)pCVar2 + 0x10))(pCVar2);
      (**(code **)(*(long *)pCVar2 + 8))(pCVar2);
    }
  }
  iVar1 = (**(code **)(*(long *)pCVar3 + 0x88))(pCVar3,"res/res.bin");
  if (iVar1 != 0) {
    pCVar2 = operator_new(0x80);
    glitch::io::CPackReader::CPackReader(pCVar2,"res/res.bin",true,false);
    (**(code **)(*(long *)pCVar3 + 0xf0))(pCVar3,pCVar2,0,1);
    iVar1 = *(int *)(pCVar2 + 8);
    *(int *)(pCVar2 + 8) = iVar1 + -1;
    if (iVar1 + -1 == 0) {
      (**(code **)(*(long *)pCVar2 + 0x10))(pCVar2);
      (**(code **)(*(long *)pCVar2 + 8))(pCVar2);
    }
  }
  iVar1 = (**(code **)(*(long *)pCVar3 + 0x88))(pCVar3,"res/effects_max_fx.bin");
  if (iVar1 != 0) {
    pCVar2 = operator_new(0x80);
    glitch::io::CPackReader::CPackReader(pCVar2,"res/effects_max_fx.bin",true,false);
    (**(code **)(*(long *)pCVar3 + 0xf0))(pCVar3,pCVar2,0,1);
    iVar1 = *(int *)(pCVar2 + 8);
    *(int *)(pCVar2 + 8) = iVar1 + -1;
    if (iVar1 + -1 == 0) {
      (**(code **)(*(long *)pCVar2 + 0x10))(pCVar2);
      (**(code **)(*(long *)pCVar2 + 8))(pCVar2);
    }
  }
  iVar1 = (**(code **)(*(long *)pCVar3 + 0x88))(pCVar3,"res/model_patch.bin");
  if (iVar1 != 0) {
    pCVar2 = operator_new(0x80);
    glitch::io::CPackReader::CPackReader(pCVar2,"res/model_patch.bin",true,false);
    (**(code **)(*(long *)pCVar3 + 0xf0))(pCVar3,pCVar2,0,1);
    iVar1 = *(int *)(pCVar2 + 8);
    *(int *)(pCVar2 + 8) = iVar1 + -1;
    if (iVar1 + -1 == 0) {
      (**(code **)(*(long *)pCVar2 + 0x10))(pCVar2);
      (**(code **)(*(long *)pCVar2 + 8))(pCVar2);
    }
  }
  iVar1 = (**(code **)(*(long *)pCVar3 + 0x88))(pCVar3,"res/model.bin");
  if (iVar1 != 0) {
    pCVar2 = operator_new(0x80);
    glitch::io::CPackReader::CPackReader(pCVar2,"res/model.bin",true,false);
    (**(code **)(*(long *)pCVar3 + 0xf0))(pCVar3,pCVar2,0,1);
    iVar1 = *(int *)(pCVar2 + 8);
    *(int *)(pCVar2 + 8) = iVar1 + -1;
    if (iVar1 + -1 == 0) {
      (**(code **)(*(long *)pCVar2 + 0x10))(pCVar2);
      (**(code **)(*(long *)pCVar2 + 8))(pCVar2);
    }
  }
  _pthread_mutex_unlock((pthread_mutex_t *)(this + 0x900));
  return 1;
}



// ==== Init_Splash_Resource @ 1000e9d04 ====

/* GameResMgr::Init_Splash_Resource(glitch::IDevice*) */

undefined8 __thiscall GameResMgr::Init_Splash_Resource(GameResMgr *this,IDevice *param_1)

{
  int iVar1;
  GlitchPackPatch *this_00;
  long *plVar2;
  
  _pthread_mutex_lock((pthread_mutex_t *)(this + 0x900));
  iVar1 = (**(code **)(**(long **)(param_1 + 0x68) + 0x88))(*(long **)(param_1 + 0x68),"init.bin");
  if (iVar1 != 0) {
    this_00 = operator_new(0x98);
    glitch::io::GlitchPackPatch::GlitchPackPatch(this_00,"init.bin",true,false);
    *(GlitchPackPatch **)(this + 0x28) = this_00;
    (**(code **)(**(long **)(param_1 + 0x68) + 0xf0))(*(long **)(param_1 + 0x68),this_00,0,1);
    plVar2 = *(long **)(this + 0x28);
    iVar1 = (int)plVar2[1] + -1;
    *(int *)(plVar2 + 1) = iVar1;
    if (iVar1 == 0) {
      (**(code **)(*plVar2 + 0x10))(plVar2);
      (**(code **)(*plVar2 + 8))(plVar2);
    }
  }
  _pthread_mutex_unlock((pthread_mutex_t *)(this + 0x900));
  return 1;
}



