// Instruction groups follow reviewed native entry order; fallthroughs stay atomic.
        case 4:
            SetStageTimer(&self->time, Words(instruction)[1]);
            self->instruction = reinterpret_cast<AnimationInstruction *>(self->scriptStart + Words(instruction)[0]);
            continue;
        case 5:
        {
            int *value = IntegerDestination(self, instruction);
            --*value;
            if (ReadI(self, instruction, 0) > 0)
            {
                SetStageTimer(&self->time, Words(instruction)[2]);
                self->instruction = reinterpret_cast<AnimationInstruction *>(self->scriptStart + Words(instruction)[1]);
                continue;
            }
            break;
        }
        case 69:
            self->flags.value &= ~1u;
            // Continue through the same event/pause operation as instruction63.
        case 63:
            if (!self->event)
            {
                self->flags.value |= 0x1000;
                goto animation_pause;
            }
            event = self->event;

        animation_event:
        {
            AnimationInstruction *fallback = 0;
            AnimationInstruction *label = reinterpret_cast<AnimationInstruction *>(self->scriptStart);
            while ((label->opcode != 64 || event != Words(label)[0]) && label->opcode != -1)
            {
                if (label->opcode == 64 && -1 == Words(label)[0]) fallback = label;
                label = Next(label);
            }
            self->flags.value &= ~0x1000u;
            self->event = 0;
            if (label->opcode != 64)
            {
                if (!fallback) goto animation_pause;
                label = fallback;
            }
            self->savedTime = self->time;
            self->savedInstruction = self->instruction;
            SetStageTimer(&self->time, label->frame);
            AnimationInstruction *next = Next(label);
            self->flags.value |= 1;
            self->instruction = next;
            continue;
        }
        case 81:
            self->time = self->savedTime;
            self->instruction = self->savedInstruction;
            continue;
// Integer/float arguments and destinations retain their separate read order.
        case 28:
        {
            int left = ReadI(self, instruction, 0);
            int right = ReadI(self, instruction, 1);
            if (left != right) goto animation_next;
            goto animation_jump;
        }
        case 29:
        {
            float left = ReadF(self, instruction, 0);
            float right = ReadF(self, instruction, 1);
            if (!(left == right)) goto animation_next;
            goto animation_jump;
        }
        case 30:
        {
            int left = ReadI(self, instruction, 0);
            int right = ReadI(self, instruction, 1);
            if (left == right) goto animation_next;
            goto animation_jump;
        }
        case 31:
        {
            float left = ReadF(self, instruction, 0);
            float right = ReadF(self, instruction, 1);
            if (!(left != right)) goto animation_next;
            goto animation_jump;
        }
        case 32:
        {
            int left = ReadI(self, instruction, 0);
            int right = ReadI(self, instruction, 1);
            if (left >= right) goto animation_next;
            goto animation_jump;
        }
        case 33:
        {
            float left = ReadF(self, instruction, 0);
            float right = ReadF(self, instruction, 1);
            if (!(left < right)) goto animation_next;
            goto animation_jump;
        }
        case 34:
        {
            int left = ReadI(self, instruction, 0);
            int right = ReadI(self, instruction, 1);
            if (left > right) goto animation_next;
            goto animation_jump;
        }
        case 35:
        {
            float left = ReadF(self, instruction, 0);
            float right = ReadF(self, instruction, 1);
            if (!(left <= right)) goto animation_next;
            goto animation_jump;
        }
        case 36:
        {
            int left = ReadI(self, instruction, 0);
            int right = ReadI(self, instruction, 1);
            if (left <= right) goto animation_next;
            goto animation_jump;
        }
        case 37:
        {
            float left = ReadF(self, instruction, 0);
            float right = ReadF(self, instruction, 1);
            if (!(left > right)) goto animation_next;
            goto animation_jump;
        }
        case 38:
        {
            int left = ReadI(self, instruction, 0);
            int right = ReadI(self, instruction, 1);
            if (left < right) goto animation_next;
            goto animation_jump;
        }
        case 39:
        {
            float left = ReadF(self, instruction, 0);
            float right = ReadF(self, instruction, 1);
            if (!(left >= right)) goto animation_next;
            goto animation_jump;
        }
        case -1:
        case 1:
            self->flags.value &= ~1u;
        case 2:
            self->instruction = 0;
            g_AnimationTimeScale = savedScale;
            return 1;
        case 86: FlagBits(self).bit29 = static_cast<unsigned int>(ReadI(self, instruction, 0)); break;
        case 88:
        {
            int script = ReadI(self, instruction, 0);
            AnimationVmId childId = CreateAnimationVmId(self->file, script, self->persistent020);
            child = ClearMissingAnimationId(&childId.value);
            goto animation_child_draw;
        }
        // Keep each factory result alive until lookup has consumed its ID.
        // The local object is the factory's hidden-result destination.
        case 96:
        {
            int script = ReadI(self, instruction, 0);
            AnimationVmId childId = CreateAnimationVmId(self->file, script, self->persistent020);
            child = ClearMissingAnimationId(&childId.value);
            InsertAnimationRelatedNode(&self->drawNode, &child->drawNode);
            State(child)->otherPosition.x = ReadF(self, instruction, 1);
            State(child)->otherPosition.y = ReadF(self, instruction, 2);
            goto animation_child_translation;
        }
        case 97:
        {
            int script = ReadI(self, instruction, 0);
            AnimationVmId childId = CreateAnimationVmId(self->file, script, self->persistent020);
            child = ClearMissingAnimationId(&childId.value);
            float x = ReadF(self, instruction, 1);
            AnimationExecutionView *positionedChild = State(child);
            positionedChild->otherPosition.x = x;
            positionedChild->otherPosition.y = ReadF(self, instruction, 2);
            goto animation_child_translation;
        }
        case 95:
        {
            int script = ReadI(self, instruction, 0);
            AnimationVmId childId = CreateAnimationVmId(self->file, script, self->persistent020);
            child = ClearMissingAnimationId(&childId.value);
            State(child)->otherPosition = self->position;
            State(child)->translation = self->translation;
            break;
        }
        case 91:
        {
            int script = ReadI(self, instruction, 0);
            AnimationVmId childId = CreateSecondaryEmitterAnimationVmId(self->file, script, self->persistent020);
            child = ClearMissingAnimationId(&childId.value);
            goto animation_child_draw;
        }
        animation_child_draw:
            InsertAnimationRelatedNode(&self->drawNode, &child->drawNode);
            {
                const CameraVector position = self->position;
                child->otherPosition = position;
            }
            goto animation_child_translation;
        case 90:
        {
            int script = ReadI(self, instruction, 0);
            AnimationVmId childId = CreateSecondaryDrawAnimationVmId(self->file, script, self->persistent020);
            child = ClearMissingAnimationId(&childId.value);
            goto animation_child_front;
        }
        case 92:
        {
            int script = ReadI(self, instruction, 0);
            AnimationVmId childId = CreateFrontSecondaryDrawAnimationVmId(self->file, script, self->persistent020);
            child = ClearMissingAnimationId(&childId.value);
            goto animation_child_front;
        }
        animation_child_front:
            InsertAnimationRelatedNode(&self->drawNode, &child->drawNode);
            State(child)->otherPosition = self->position;
        animation_child_translation:
            State(child)->translation = self->translation;
            break;
        case 3:
        {
            self->flags.value |= 1;
            int sprite;
            if (self->spriteTransform) sprite = self->spriteTransform(self, ReadI(self, instruction, 0));
            else sprite = ReadI(self, instruction, 0);
            reinterpret_cast<SpriteBindingFileView *>(self->file)->BindAnimationSprite(self, sprite);
            self->spriteFrame = self->time.current;
            break;
        }
        case 102:
        {
            self->flags.value |= 1;
            int sprite;
            if (self->spriteTransform)
            {
                int first = ReadI(self, instruction, 0);
                unsigned int count = ReadI(self, instruction, 1);
                int value = Add(static_cast<int>(RandomNext32(&g_TextRandomState) % count), first);
                sprite = self->spriteTransform(self, value);
            }
            else
            {
                int first = ReadI(self, instruction, 0);
                unsigned int count = ReadI(self, instruction, 1);
                sprite = Add(static_cast<int>(RandomNext32(&g_TextRandomState) % count), first);
            }
            reinterpret_cast<SpriteBindingFileView *>(self->file)->BindAnimationSprite(self, sprite);
            self->spriteFrame = self->time.current;
            break;
        }
        case 50:
            self->scale.x = ReadF(self, instruction, 0);
            self->scale.y = ReadF(self, instruction, 1);
            self->flags.value |= 8;
            break;
        case 51: Byte(self, 0x377) = static_cast<unsigned char>(ReadI(self, instruction, 0)); break;
        case 52:
            Byte(self, 0x376) = static_cast<unsigned char>(ReadI(self, instruction, 0));
            Byte(self, 0x375) = static_cast<unsigned char>(ReadI(self, instruction, 1));
            Byte(self, 0x374) = static_cast<unsigned char>(ReadI(self, instruction, 2));
            break;
        case 77: Byte(self, 0x37b) = static_cast<unsigned char>(ReadI(self, instruction, 0)); break;
        case 76:
            Byte(self, 0x37a) = static_cast<unsigned char>(ReadI(self, instruction, 0));
            Byte(self, 0x379) = static_cast<unsigned char>(ReadI(self, instruction, 1));
            Byte(self, 0x378) = static_cast<unsigned char>(ReadI(self, instruction, 2));
            break;
        case 61:
        {
            AnimationVmFlags flags = self->flags;
            unsigned int &word = flags.value;
            word ^= 0x200u;
            word |= 8u;
            self->flags = flags;
            self->scale.x = static_cast<float>(self->scale.x * -1.0);
            break;
        }
        case 62:
        {
            AnimationVmFlags flags = self->flags;
            unsigned int &word = flags.value;
            word ^= 0x400u;
            word |= 8u;
            self->flags = flags;
            self->scale.y = static_cast<float>(self->scale.y * -1.0);
            break;
        }
        case 49:
            self->rotation.x = ReadF(self, instruction, 0);
            self->rotation.y = ReadF(self, instruction, 1);
            self->rotation.z = ReadF(self, instruction, 2);
            self->flags.value |= 4;
            break;
        case 53:
            self->angularVelocity.x = ReadF(self, instruction, 0);
            self->angularVelocity.y = ReadF(self, instruction, 1);
            self->angularVelocity.z = ReadF(self, instruction, 2);
            self->flags.value |= 4;
            break;
        case 54:
            self->scaleVelocity.x = ReadF(self, instruction, 0);
            self->scaleVelocity.y = ReadF(self, instruction, 1);
            break;
        case 55:
        {
            int duration = ReadI(self, instruction, 1);
            SetAnimationAlphaTween(self, duration, 0, Byte(self, 0x377), static_cast<unsigned char>(Words(instruction)[0]));
            break;
        }
        case 66: FlagBits(self).bits04 = static_cast<unsigned int>(Words(instruction)[0]); break;
        case 48:
            if (!(self->flags.value & 0x100))
            {
                float z = ReadF(self, instruction, 2);
                float y = ReadF(self, instruction, 1);
                CameraVector value = {ReadF(self, instruction, 0), y, z};
                self->position = value;
            }
            else
            {
                float z = ReadF(self, instruction, 2);
                float y = ReadF(self, instruction, 1);
                CameraVector value = {ReadF(self, instruction, 0), y, z};
                self->otherPosition = value;
            }
            break;
        case 75: RewindSecondaryTimer(&self->time, ReadI(self, instruction, 0)); break;
        case 72: FlagBits(self).bit00 = Words(instruction)[0]; break;
        case 65:
        {
            unsigned short *values = reinterpret_cast<unsigned short *>(instruction + 1);
            FlagBits(self).bits18 = static_cast<unsigned int>(values[0]);
            ReplaceBits(self->flags.value, static_cast<unsigned int>(values[1]) << 20, 0x300000);
            break;
        }
        case 70: self->uVelocity = ReadF(self, instruction, 0); break;
        case 71: self->vVelocity = ReadF(self, instruction, 0); break;
        case 73: FlagBits(self).bit11 = static_cast<unsigned int>(Words(instruction)[0]); break;
        case 74: FlagBits(self).bit13 = static_cast<unsigned int>(Words(instruction)[0]); break;
        case 89: FlagBits(self).bit31 = static_cast<unsigned int>(Words(instruction)[0]); break;
        case 56:
        {
            self->positionTween.duration = ReadI(self, instruction, 0);
            self->positionTween.control1 = g_AnimationExecutionZero;
            self->positionTween.control2 = g_AnimationExecutionZero;
            self->positionTween.mode = Words(instruction)[1];
            CameraVector initial;
            if (!(self->flags.value & 0x100))
                initial = self->position;
            else
                initial = self->otherPosition;
            self->positionTween.initial = initial;
            float z = ReadF(self, instruction, 4);
            float y = ReadF(self, instruction, 3);
            float x = ReadF(self, instruction, 2);
            CameraVector target = {x, y, z};
            self->positionTween.target = target;
            ResetAnimationVectorTweenTime(&self->positionTween);
            break;
        }
        case 100:
        {
            CameraVector control1;
            control1.x = ReadF(self, instruction, 1);
            control1.y = ReadF(self, instruction, 2);
            control1.z = ReadF(self, instruction, 3);
            CameraVector control2;
            control2.x = ReadF(self, instruction, 7);
            control2.y = ReadF(self, instruction, 8);
            control2.z = ReadF(self, instruction, 9);
            self->positionTween.duration = ReadI(self, instruction, 0);
            self->positionTween.control1 = control1;
            self->positionTween.control2 = control2;
            self->positionTween.mode = 8;
            unsigned int initialX;
            unsigned int initialY;
            unsigned int initialZ;
            unsigned int *initialWords =
                reinterpret_cast<unsigned int *>(&self->positionTween.initial);
            if (!(self->flags.value & 0x100))
            {
                initialX = *reinterpret_cast<unsigned int *>(&self->position.x);
                initialY = *reinterpret_cast<unsigned int *>(&self->position.y);
                initialZ = *reinterpret_cast<unsigned int *>(&self->position.z);
            }
            else
            {
                initialX = *reinterpret_cast<unsigned int *>(&self->otherPosition.x);
                initialY = *reinterpret_cast<unsigned int *>(&self->otherPosition.y);
                initialZ = *reinterpret_cast<unsigned int *>(&self->otherPosition.z);
            }
            initialWords[0] = initialX;
            initialWords[1] = initialY;
            initialWords[2] = initialZ;
            float z = ReadF(self, instruction, 6);
            float y = ReadF(self, instruction, 5);
            float x = ReadF(self, instruction, 4);
            CameraVector target = {x, y, z};
            self->positionTween.target = target;
            ResetAnimationVectorTweenTime(&self->positionTween);
            break;
        }
        case 57:
        {
            AnimationColorTriple initial = {Byte(self, 0x374), Byte(self, 0x375), Byte(self, 0x376)};
            int blue = ReadI(self, instruction, 4);
            int green = ReadI(self, instruction, 3);
            int red = ReadI(self, instruction, 2);
            AnimationColorTriple target = {static_cast<unsigned char>(blue),
                static_cast<unsigned char>(green), static_cast<unsigned char>(red)};
            int duration = ReadI(self, instruction, 0);
            SetAnimationColorTween(self, &target, &initial, duration, static_cast<unsigned char>(Words(instruction)[1]));
            break;
        }
        case 58:
        {
            unsigned char target = static_cast<unsigned char>(ReadI(self, instruction, 2));
            int duration = ReadI(self, instruction, 0);
            SetAnimationAlphaTween(self, duration, static_cast<unsigned char>(Words(instruction)[1]), Byte(self, 0x377), target);
            break;
        }
        case 78:
        {
            AnimationColorTriple initial = {Byte(self, 0x378), Byte(self, 0x379), Byte(self, 0x37a)};
            int blue = ReadI(self, instruction, 4);
            int green = ReadI(self, instruction, 3);
            int red = ReadI(self, instruction, 2);
            AnimationColorTriple target = {static_cast<unsigned char>(blue),
                static_cast<unsigned char>(green), static_cast<unsigned char>(red)};
            int duration = ReadI(self, instruction, 0);
            SetAnimationColor2Tween(self, &target, &initial, duration, static_cast<unsigned char>(Words(instruction)[1]));
            break;
        }
        case 79:
        {
            unsigned char target = static_cast<unsigned char>(ReadI(self, instruction, 2));
            int duration = ReadI(self, instruction, 0);
            SetAnimationAlpha2Tween(self, duration, static_cast<unsigned char>(Words(instruction)[1]), Byte(self, 0x37b), target);
            break;
        }
        case 59:
        {
            float z = ReadF(self, instruction, 4);
            float y = ReadF(self, instruction, 3);
            float x = ReadF(self, instruction, 2);
            CameraVector target = {x, y, z};
            self->rotationTween.duration = ReadI(self, instruction, 0);
            self->rotationTween.control1 = g_AnimationExecutionZero;
            self->rotationTween.control2 = g_AnimationExecutionZero;
            self->rotationTween.mode = Words(instruction)[1];
            self->rotationTween.initial = self->rotation;
            self->rotationTween.target = target;
            ResetAnimationVectorTweenTime(&self->rotationTween);
            self->flags.value |= 4;
            break;
        }
        case 60:
        {
            float y = ReadF(self, instruction, 3);
            AnimationFloatPair target(ReadF(self, instruction, 2), y);
            int duration = ReadI(self, instruction, 0);
            SetAnimationScaleTween(self, &self->scale, &target, duration, static_cast<unsigned char>(Words(instruction)[1]));
            self->flags.value |= 8;
            break;
        }
        case 93:
        {
            float target = ReadF(self, instruction, 2);
            self->uVelocityTween.duration = ReadI(self, instruction, 0);
            self->uVelocityTween.control1 = 0.0f;
            self->uVelocityTween.control2 = 0.0f;
            self->uVelocityTween.mode = Words(instruction)[1];
            self->uVelocityTween.initial = self->uVelocity;
            self->uVelocityTween.target = target;
            ResetAnimationScalarTweenTime(reinterpret_cast<AnimationScalarTweenTimeView *>(&self->uVelocityTween));
            break;
        }
        case 94:
        {
            float target = ReadF(self, instruction, 2);
            self->vVelocityTween.duration = ReadI(self, instruction, 0);
            self->vVelocityTween.control1 = 0.0f;
            self->vVelocityTween.control2 = 0.0f;
            self->vVelocityTween.mode = Words(instruction)[1];
            self->vVelocityTween.initial = self->vVelocity;
            self->vVelocityTween.target = target;
            ResetAnimationScalarTweenTime(reinterpret_cast<AnimationScalarTweenTimeView *>(&self->vVelocityTween));
            break;
        }
        case 67:
        {
            AnimationExecutionFlagBits &flags = FlagBits(self);
            flags.bits22 = static_cast<unsigned int>(Words(instruction)[0]);
            if (flags.bits22 == 10) InitializeFanAnimationVm(self);
            break;
        }
        case 83:
            self->position = self->translation;
            self->translation.x = 0.0f;
            self->translation.y = 0.0f;
            self->translation.z = 0.0f;
            break;
        case 84:
            self->flags.value = (self->flags.value & ~0x1800000u) | 0x2400000;
            self->vertices = static_cast<RenderVertex *>(malloc(static_cast<unsigned int>(ReadI(self, instruction, 0)) * 56u));
            break;
        case 101:
            self->flags.value = (self->flags.value & ~0x800000u) | 0x3400000;
            self->vertices = static_cast<RenderVertex *>(malloc(static_cast<unsigned int>(ReadI(self, instruction, 0)) * 56u));
            break;

        case 98:
        {
            CameraVector quad[4];
            BuildModeQuad(self, quad);
            SetAnimationUv(&self->uv[0], &quad[0]);
            SetAnimationUv(&self->uv[1], &quad[1]);
            SetAnimationUv(&self->uv[2], &quad[2]);
            SetAnimationUv(&self->uv[3], &quad[3]);
            break;
        }
        case 99: Flag2Bits(self).bit02 = ReadI(self, instruction, 0); break;
        case 6:
        {
            int right = ReadI(self, instruction, 1);
            int *destination = IntegerDestination(self, instruction);
            *destination = right;
            break;
        }
        case 7:
            *FloatDestination(self, instruction) = ReadF(self, instruction, 1);
            break;
        case 18:
        {
            int left = ReadI(self, instruction, 1);
            int right = ReadI(self, instruction, 2);
            int *destination = IntegerDestination(self, instruction);
            *destination = Add(right, left);
            break;
        }
        case 19:
        {
            float left = ReadF(self, instruction, 1);
            float right = ReadF(self, instruction, 2);
            float *destination = FloatDestination(self, instruction);
            *destination = right + left;
            break;
        }
        case 20:
        {
            int left = ReadI(self, instruction, 1);
            int right = ReadI(self, instruction, 2);
            int *destination = IntegerDestination(self, instruction);
            *destination = Subtract(left, right);
            break;
        }
        case 21:
        {
            float left = ReadF(self, instruction, 1);
            float right = ReadF(self, instruction, 2);
            float *destination = FloatDestination(self, instruction);
            *destination = left - right;
            break;
        }
        case 22:
        {
            int left = ReadI(self, instruction, 1);
            int right = ReadI(self, instruction, 2);
            int *destination = IntegerDestination(self, instruction);
            *destination = Multiply(right, left);
            break;
        }
        case 23:
        {
            float left = ReadF(self, instruction, 1);
            float right = ReadF(self, instruction, 2);
            float *destination = FloatDestination(self, instruction);
            *destination = right * left;
            break;
        }
        case 24:
        {
            int left = ReadI(self, instruction, 1);
            int right = ReadI(self, instruction, 2);
            int *destination = IntegerDestination(self, instruction);
            *destination = left / right;
            break;
        }
        case 25:
        {
            float left = ReadF(self, instruction, 1);
            float right = ReadF(self, instruction, 2);
            float *destination = FloatDestination(self, instruction);
            *destination = left / right;
            break;
        }
        case 26:
        {
            int left = ReadI(self, instruction, 1);
            int right = ReadI(self, instruction, 2);
            int *destination = IntegerDestination(self, instruction);
            *destination = left % right;
            break;
        }
        case 27:
            *FloatDestination(self, instruction) = fmodf(ReadF(self, instruction, 1), ReadF(self, instruction, 2));
            break;
        case 8:
        {
            int right = ReadI(self, instruction, 1);
            int *destination = IntegerDestination(self, instruction);
            *destination = Add(*destination, right);
            break;
        }
        case 9:
        {
            float right = ReadF(self, instruction, 1);
            float *destination = FloatDestination(self, instruction);
            *destination = right + *destination;
            break;
        }
        case 10:
        {
            int right = ReadI(self, instruction, 1);
            int *destination = IntegerDestination(self, instruction);
            *destination = Subtract(*destination, right);
            break;
        }
        case 11:
        {
            float right = ReadF(self, instruction, 1);
            float *destination = FloatDestination(self, instruction);
            *destination = *destination - right;
            break;
        }
        case 12:
        {
            int right = ReadI(self, instruction, 1);
            int *destination = IntegerDestination(self, instruction);
            *destination = Multiply(*destination, right);
            break;
        }
        case 13:
        {
            float right = ReadF(self, instruction, 1);
            float *destination = FloatDestination(self, instruction);
            *destination = *destination * right;
            break;
        }
        case 14:
        {
            int right = ReadI(self, instruction, 1);
            int *destination = IntegerDestination(self, instruction);
            *destination = *destination / right;
            break;
        }
        case 15:
        {
            float right = ReadF(self, instruction, 1);
            float *destination = FloatDestination(self, instruction);
            *destination = *destination / right;
            break;
        }
        case 16:
        {
            int right = ReadI(self, instruction, 1);
            int *destination = IntegerDestination(self, instruction);
            *destination = *destination % right;
            break;
        }
        case 17:
        {
            const float result = fmodf(ReadF(self, instruction, 0), ReadF(self, instruction, 1));
            float *const encoded = Floats(instruction);
            float *destination;
            if (!(instruction->variables & 1))
                destination = encoded;
            else
                destination = AnimationFloatDestination(self, encoded);
            *destination = result;
            break;
        }
        case 40:
        {
            unsigned int result;
            if (reinterpret_cast<unsigned char *>(&self->flags.value)[3] & 0x40)
            {
                unsigned int maximum = ReadI(self, instruction, 1);
                if (maximum) result = RandomNext32(&g_AnimationSceneRandomState) % maximum;
                else result = 0;
            }
            else
            {
                unsigned int maximum = ReadI(self, instruction, 1);
                if (maximum) result = RandomNext32(&g_TextRandomState) % maximum;
                else result = 0;
            }
            *IntegerDestination(self, instruction) = static_cast<int>(result);
            break;
        }
        case 41:
        {
            float result;
            if (self->flags.value & 0x40000000u)
            {
                result = ReadF(self, instruction, 1);
                const float &limit = result;
                result = AnimationRandomRange(&g_AnimationSceneRandomState, limit);
            }
            else
            {
                const float limit = ReadF(self, instruction, 1);
                result = AnimationRandomRange(&g_TextRandomState, limit);
            }
            float *destination = Floats(instruction);
            if (instruction->variables & 1)
                destination = AnimationFloatDestination(self, destination);
            *destination = result;
            goto animation_next;
        }
        case 42:
        {
            float value = ReadF(self, instruction, 1);
            float *destination = FloatDestination(self, instruction);
            *destination = SecondaryUnaryMathA(value);
            break;
        }
        case 43:
        {
            float value = ReadF(self, instruction, 1);
            float *destination = FloatDestination(self, instruction);
            *destination = SecondaryUnaryMathB(value);
            break;
        }
        case 44:
        {
            float value = ReadF(self, instruction, 1);
            float *destination = FloatDestination(self, instruction);
            *destination = AnimationUnaryMathC(value);
            break;
        }
        case 45:
            *FloatDestination(self, instruction) = acosf(ReadF(self, instruction, 1));
            break;
        case 46:
        {
            float value = ReadF(self, instruction, 1);
            const float result = static_cast<float>(atan(value));
            float *const encoded = Floats(instruction);
            float *destination = (instruction->variables & 1) ? AnimationFloatDestination(self, encoded) : encoded;
            *destination = result;
            goto animation_next;
        }
        case 47:
        {
            float value = ReadF(self, instruction, 0);
            float *destination = FloatDestination(self, instruction);
            *destination = AddAngles(value, 0.0f);
            break;
        }

        case 85: FlagBits(self).bit28 = static_cast<unsigned int>(static_cast<unsigned char>(Words(instruction)[0])); break;
        case 68: self->persistent020 = static_cast<unsigned char>(Words(instruction)[0]); break;
        case 80: FlagBits(self).bit15 = static_cast<unsigned int>(static_cast<unsigned char>(Words(instruction)[0])); break;
        case 82: FlagBits(self).bit27 = static_cast<unsigned int>(static_cast<unsigned char>(Words(instruction)[0])); break;
        case 87: FlagBits(self).bit30 = static_cast<unsigned char>(Words(instruction)[0]); break;
