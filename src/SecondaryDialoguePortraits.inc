            switch (g_StageVariant)
            {
            case 1:
                switch (g_MeshEffectSelection0)
                {
                case 0:
                    BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x28),
                        reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x10));
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x2c, 0x18);
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x30, 0x21);
                    break;
                case 1:
                    BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x3c),
                        reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x10));
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x40, 0x18);
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x44, 0x21);
                    break;
                }
                break;
            case 2:
                switch (g_MeshEffectSelection0)
                {
                case 0:
                    BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x28),
                        reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x8));
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x2c, 0x10);
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x30, 0x19);
                    break;
                case 1:
                    BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x3c),
                        reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x8));
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x40, 0x10);
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x44, 0x19);
                    break;
                }
                break;
            case 3:
                switch (g_MeshEffectSelection0)
                {
                case 0:
                    BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x28),
                        reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x8));
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x2c, 0x11);
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x30, 0x1a);
                    break;
                case 1:
                    BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x3c),
                        reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x8));
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x40, 0x11);
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x44, 0x1a);
                    break;
                }
                break;
            case 4:
                switch (g_MeshEffectSelection0)
                {
                case 0:
                    BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x28),
                        reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x12));
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x2c, 0x1b);
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x30, 0x24);
                    break;
                case 1:
                    BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x3c),
                        reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x12));
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x40, 0x1b);
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x44, 0x24);
                    break;
                }
                break;
            case 5:
                switch (g_MeshEffectSelection0)
                {
                case 0:
                    BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x29),
                        reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x10));
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x2d, 0x19);
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x31, 0x22);
                    break;
                case 1:
                    BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x3d),
                        reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x10));
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x41, 0x19);
                    BindPortraitSprite(self, SecondaryActorFile(0x48), 0x45, 0x22);
                    break;
                }
                break;
            case 6:
                switch (g_MeshEffectSelection0)
                {
                case 0:
                    if (self->mode == 2)
                    {
                        BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x29),
                            reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x3c));
                        BindPortraitSprite(self, SecondaryActorFile(0x48), 0x2d, 0x44);
                        BindPortraitSprite(self, SecondaryActorFile(0x48), 0x31, 0x4c);
                    }
                    else
                    {
                        BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x2a),
                            reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x1d));
                        BindPortraitSprite(self, SecondaryActorFile(0x48), 0x2e, 0x26);
                        BindPortraitSprite(self, SecondaryActorFile(0x48), 0x32, 0x2f);
                    }
                    break;
                case 1:
                    if (self->mode == 2)
                    {
                        BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x3d),
                            reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x3c));
                        BindPortraitSprite(self, SecondaryActorFile(0x48), 0x41, 0x44);
                        BindPortraitSprite(self, SecondaryActorFile(0x48), 0x45, 0x4c);
                    }
                    else
                    {
                        BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x3e),
                            reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x1d));
                        BindPortraitSprite(self, SecondaryActorFile(0x48), 0x42, 0x26);
                        BindPortraitSprite(self, SecondaryActorFile(0x48), 0x46, 0x2f);
                    }
                    break;
                }
                break;
            case 7:
                switch (g_MeshEffectSelection0)
                {
                case 0:
                    if (self->mode == 2)
                    {
                        BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x28),
                            reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x35));
                        BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x2c),
                            reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x3d));
                        BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x30),
                            reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x45));
                    }
                    else
                    {
                        int sprite0 = Argument(self) < 12 ? Argument(self) + 0xd : Argument(self) + 0x29;
                        BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x28),
                            reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), sprite0);
                        int sprite1 = Argument(self) < 12 ? Argument(self) + 0x19 : Argument(self) + 0x31;
                        BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x2c),
                            reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), sprite1);
                        int sprite2 = Argument(self) < 12 ? Argument(self) + 0x25 : Argument(self) + 0x39;
                        BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x30),
                            reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), sprite2);
                    }
                    break;
                case 1:
                    if (self->mode == 2)
                    {
                        BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x3c),
                            reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x35));
                        BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x40),
                            reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x3d));
                        BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x44),
                            reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), AddInteger(Argument(self), 0x45));
                    }
                    else
                    {
                        int sprite0 = Argument(self) < 12 ? Argument(self) + 0xd : Argument(self) + 0x29;
                        BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x3c),
                            reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), sprite0);
                        int sprite1 = Argument(self) < 12 ? Argument(self) + 0x19 : Argument(self) + 0x31;
                        BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x40),
                            reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), sprite1);
                        int sprite2 = Argument(self) < 12 ? Argument(self) + 0x25 : Argument(self) + 0x39;
                        BindSecondaryDialogueSprite(FindSecondaryDialogueChild(&self->opponent, 0x44),
                            reinterpret_cast<AnimationDocumentView *>(SecondaryActorFile(0x48)), sprite2);
                    }
                    break;
                }
                break;
            }
