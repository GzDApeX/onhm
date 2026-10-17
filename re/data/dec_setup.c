// refs to 0x100bfb470:
//   from 10119d2a1  (no fn)
//   from 100bfb3e4  in layoutSubviews @ 100bfaf68

// ==== layoutSubviews @ 100bfaf68 ====

/* Function Stack Size: 0x10 bytes */

void ONHMNativeGameView::layoutSubviews(ID param_1,SEL param_2)

{
  undefined *self;
  bool bVar1;
  ID IVar2;
  ulong uVar3;
  ID IVar4;
  ID IVar5;
  dispatch_queue_t pdVar6;
  cfstringStruct *pcVar7;
  int iVar8;
  double *pdVar9;
  int iVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  double extraout_d0;
  double extraout_d0_00;
  double extraout_d0_01;
  double extraout_d0_02;
  double extraout_d0_03;
  double dVar17;
  double in_d2;
  double dVar18;
  double in_d3;
  double dVar19;
  undefined *local_b0;
  undefined8 local_a8;
  code *local_a0;
  undefined *puStack_98;
  ID local_90;
  ID IStack_88;
  ID local_80;
  ID IStack_78;
  double dStack_70;
  double local_68;
  
  objc_stub::bounds(param_1);
  _CGRectInset();
  lVar11 = (long)_status;
  objc_stub::setFrame_(*(ID *)(param_1 + lVar11));
  objc_stub::bounds(param_1);
  uVar15 = _CGRectGetMidX();
  objc_stub::bounds(param_1);
  uVar16 = _CGRectGetMidY();
  objc_stub::setCenter_(*(ID *)(param_1 + (long)_indicator),uVar15,uVar16);
  objc_stub::bounds(param_1);
  objc_stub::setFrame_(*(ID *)(param_1 + (long)_logo));
  lVar12 = (long)_graphicsFailed;
  if (((((*(byte *)(param_1 + lVar12) & 1) != 0) || (*(char *)(param_1 + (long)_active) != '\x01'))
      || (IVar2 = objc_stub::window(param_1), IVar2 == 0)) ||
     ((objc_stub::bounds(param_1), in_d2 < 2.0 || (objc_stub::bounds(param_1), in_d3 < 2.0)))) {
    return;
  }
  GlitchGLView::setCurrentContext(param_1);
  IVar2 = EAGLContext::currentContext((ID)PTR__OBJC_CLASS___EAGLContext_100f82ff8);
  IVar2 = EAGLContext::API(IVar2);
  if (IVar2 == 2) {
    IVar2 = objc_stub::superview(param_1);
    if (IVar2 == 0) {
      pdVar9 = &dStack_70;
      IVar2 = param_1;
    }
    else {
      IVar2 = objc_stub::superview(param_1);
      pdVar9 = &local_68;
    }
    objc_stub::bounds(IVar2);
    *pdVar9 = in_d3;
    dVar18 = in_d2;
    dVar19 = in_d3;
    IVar2 = objc_stub::window(param_1);
    IVar2 = objc_stub::screen(IVar2);
    objc_stub::scale(IVar2);
    iVar8 = (int)(in_d2 * extraout_d0);
    IVar2 = objc_stub::window(param_1);
    IVar2 = objc_stub::screen(IVar2);
    objc_stub::scale(IVar2);
    iVar10 = (int)(in_d3 * extraout_d0_00);
    if ((*(byte *)(param_1 + (long)_attempted) & 1) != 0) {
      if (_g_pApplication != (ApplicationImpl *)0x0) {
        objc_stub::bounds(param_1);
        objc_stub::contentScaleFactor(param_1);
        objc_stub::bounds(param_1);
        objc_stub::contentScaleFactor(param_1);
        lVar13 = (long)GlitchGLView::backingWidth;
        if ((*(int *)(param_1 + lVar13) != (int)(extraout_d0_01 * dVar18)) ||
           (*(int *)(param_1 + (long)GlitchGLView::backingHeight) != (int)(extraout_d0_02 * dVar19))
           ) {
          cancelGameTouches(param_1);
          stopAnimation(param_1);
          lVar14 = (long)_graphicsReady;
          *(undefined1 *)(param_1 + lVar14) = 0;
          bVar1 = GlitchGLView::resizeFrameBuffer(param_1);
          if ((bVar1 & 1) == 0) {
            *(undefined1 *)(param_1 + lVar12) = 1;
            stopAnimation(param_1);
            _GamePause();
            objc_stub::setHidden_(*(ID *)(param_1 + lVar11),0);
            IVar2 = *(ID *)(param_1 + lVar11);
            pcVar7 = &cf_Framebufferresizefailed;
            goto LAB_100bfb0bc;
          }
          ApplicationImpl::ResizeLandscape
                    (_g_pApplication,*(int *)(param_1 + lVar13),
                     *(int *)(param_1 + (long)GlitchGLView::backingHeight),iVar8,iVar10);
          *(undefined1 *)(param_1 + lVar14) = 1;
        }
      }
LAB_100bfb200:
      startAnimation(param_1);
      return;
    }
    lVar13 = (long)_assetDirectory;
    if (*(long *)(param_1 + lVar13) == 0) {
      if ((*(byte *)(param_1 + (long)_assetPreparing) & 1) != 0) {
        return;
      }
      *(undefined1 *)(param_1 + (long)_assetPreparing) = 1;
      objc_stub::setText_(*(ID *)(param_1 + lVar11),&cf_ck_WQYv__h8nbDnzP_);
      IVar2 = NSBundle::mainBundle((ID)PTR__OBJC_CLASS___NSBundle_100f82f48);
      IVar2 = NSBundle::resourcePath(IVar2);
      IVar2 = NSBundle::stringByAppendingPathComponent_(IVar2,&cf_ONHMAssets);
      self = PTR__OBJC_CLASS___NSData_100f83098;
      IVar4 = NSBundle::mainBundle((ID)PTR__OBJC_CLASS___NSBundle_100f82f48);
      IVar4 = NSBundle::resourcePath(IVar4);
      IVar4 = NSBundle::stringByAppendingPathComponent_(IVar4,&cf_ONHMAssetManifest_json);
      IVar4 = NSData::dataWithContentsOfFile_((ID)self,IVar4);
      IVar5 = _NSSearchPathForDirectoriesInDomains(0xe,1,1);
      IVar5 = objc_stub::firstObject(IVar5);
      pdVar6 = _dispatch_get_global_queue(0x11,0);
      local_b0 = PTR___NSConcreteStackBlock_100f7c480;
      local_a8 = DAT_100e33da8;
      local_a0 = FUN_100bfb470;
      puStack_98 = &DAT_100f7aa20;
      local_90 = IVar2;
      IStack_88 = IVar4;
      local_80 = IVar5;
      IStack_78 = param_1;
      _dispatch_async(pdVar6,&local_b0);
      return;
    }
    *(undefined1 *)(param_1 + (long)_attempted) = 1;
    uVar3 = ONHMPrepareNativeRuntime(*(NSString **)(param_1 + lVar13));
    if ((uVar3 & 1) == 0) {
      IVar2 = *(ID *)(param_1 + lVar11);
      pcVar7 = &cf_Gameresourcesarenotpackagedinthisbuild;
    }
    else {
      _DetectDeviceSDK();
      IVar2 = objc_stub::window(param_1);
      IVar2 = objc_stub::screen(IVar2);
      objc_stub::scale(IVar2);
      _Screen_Scale = (float)extraout_d0_03;
      GlitchGLView::setScreenScaleFactor_(param_1,_Screen_Scale);
      DisplayLayout::SetPhysicalDisplaySize(iVar8,iVar10);
      objc_stub::bounds(param_1);
      dVar17 = (double)_Screen_Scale;
      objc_stub::bounds(param_1);
      DisplayLayout::Update((int)(dVar18 * dVar17),(int)(dVar19 * (double)_Screen_Scale));
      initRelatedToDevice(param_1);
      _GameInit();
      if (((_g_pApplication != (ApplicationImpl *)0x0) &&
          (1 < *(int *)(param_1 + (long)GlitchGLView::backingWidth))) &&
         (1 < *(int *)(param_1 + (long)GlitchGLView::backingHeight))) {
        ApplicationImpl::ResizeLandscape
                  (_g_pApplication,*(int *)(param_1 + (long)GlitchGLView::backingWidth),
                   *(int *)(param_1 + (long)GlitchGLView::backingHeight),iVar8,iVar10);
        *(undefined1 *)(param_1 + (long)_graphicsReady) = 1;
        ONHMLoadIOSDisplaySettings();
        objc_stub::setHidden_(*(ID *)(param_1 + lVar11),1);
        _GameResume();
        goto LAB_100bfb200;
      }
      *(undefined1 *)(param_1 + lVar12) = 1;
      _GameEnd();
      IVar2 = *(ID *)(param_1 + lVar11);
      pcVar7 = &cf_Gamegraphicsinitializationfailed;
    }
  }
  else {
    *(undefined1 *)(param_1 + lVar12) = 1;
    IVar2 = *(ID *)(param_1 + lVar11);
    pcVar7 = &cf_OpenGLES2initializationfailed;
  }
LAB_100bfb0bc:
  objc_stub::setText_(IVar2,pcVar7);
  return;
}



