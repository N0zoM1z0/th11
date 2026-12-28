    if (self->angularVelocity.x != 0.0f)
    {
        self->rotation.x = AddAngles(self->rotation.x, g_AnimationTimeScale * self->angularVelocity.x);
        self->flags.value |= 4;
    }
    if (self->angularVelocity.y != 0.0f)
    {
        self->rotation.y = AddAngles(self->rotation.y, self->angularVelocity.y * g_AnimationTimeScale);
        self->flags.value |= 4;
    }
    if (self->angularVelocity.z != 0.0f)
    {
        self->rotation.z = AddAngles(self->rotation.z, g_AnimationTimeScale * self->angularVelocity.z);
        self->flags.value |= 4;
    }
    if (self->scaleVelocity.y != 0.0f)
    {
        self->scale.y += self->scaleVelocity.y * g_AnimationTimeScale;
        self->flags.value |= 8;
    }
    if (self->scaleVelocity.x != 0.0f)
    {
        self->scale.x += self->scaleVelocity.x * g_AnimationTimeScale;
        self->flags.value |= 0xc;
    }
    self->uOffset += self->uVelocity * g_AnimationTimeScale;
    if (self->uOffset >= 1.0f) self->uOffset -= 1.0f;
    else if (self->uOffset < 0.0f) self->uOffset += 1.0f;
    self->vOffset += self->vVelocity * g_AnimationTimeScale;
    if (self->vOffset >= 1.0f) self->vOffset -= 1.0f;
    else if (self->vOffset < 0.0f) self->vOffset += 1.0f;
    if (self->flags.value & 0x2000)
    {
        const CameraVector *delta = reinterpret_cast<CameraVector *>(
            reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x524);
        vm->translation.x += delta->x;
        self->translation.y = delta->y + self->translation.y;
        self->translation.z += delta->z;
    }
    if (self->flags2 & 4)
    {
        CameraVector quad[4];
        BuildModeQuad(self, quad);
        InlineUv(&self->uv[0], &quad[0]);
        InlineUv(&self->uv[1], &quad[1]);
        InlineUv(&self->uv[2], &quad[2]);
        InlineUv(&self->uv[3], &quad[3]);
    }
    if (self->positionTween.duration)
    {
        if (!(self->flags.value & 0x100u)) self->position = self->positionTween.Step();
        else self->otherPosition = self->positionTween.Step();
    }
    if (self->colorTween.duration)
    {
        AnimationTweenColorResult color = StepAnimationIntVectorTween(&self->colorTween);
        Byte(self, 0x376) = static_cast<unsigned char>(color.z);
        Byte(self, 0x375) = static_cast<unsigned char>(color.y);
        Byte(self, 0x374) = static_cast<unsigned char>(color.x);
    }
    if (self->alphaTween.duration) Byte(self, 0x377) = static_cast<unsigned char>(StepAnimationIntScalarTween(&self->alphaTween));
    if (self->scaleTween.duration)
    {
        self->scale = StepAnimationFloatPairTween(&self->scaleTween);
        self->flags.value |= 8;
    }
    if (self->rotationTween.duration)
    {
        self->rotation = self->rotationTween.Step();
        self->flags.value |= 4;
    }
    if (self->color2Tween.duration)
    {
        AnimationTweenColorResult color = StepAnimationIntVectorTween(&self->color2Tween);
        Byte(self, 0x37a) = static_cast<unsigned char>(color.z);
        Byte(self, 0x379) = static_cast<unsigned char>(color.y);
        Byte(self, 0x378) = static_cast<unsigned char>(color.x);
    }
    if (self->alpha2Tween.duration) Byte(self, 0x37b) = static_cast<unsigned char>(StepAnimationIntScalarTween(&self->alpha2Tween));
    if (self->uVelocityTween.duration) self->uVelocity = StepAnimationFloatScalarTween(&self->uVelocityTween);
    if (self->vVelocityTween.duration) self->vVelocity = StepAnimationFloatScalarTween(&self->vVelocityTween);
    unsigned int stripWord = self->flags.value;
    const AnimationFloatPair *stripUv = self->uv;
    unsigned int mode = (stripWord >> 22) & 15;
    if (mode == 9)
    {
        angle = self->rotation.z;
        int count = self->integerVariables[0] - 1;
        float denominator = static_cast<float>(self->integerVariables[0] - 1);
        RenderVertex *vertex = self->vertices;
        float angleStep = 6.2831855f / denominator;
        v = 0.0f;
        float vStep = static_cast<float>(self->integerVariables[1]) / denominator;
        stripWord = (stripWord & 0x8000) ? self->color2 : self->color;
        for (int i = 0; i < count; ++i)
        {
            {
                const StripVector &position = reinterpret_cast<const StripVector &>(self->position);
                vertex[0].color = stripWord;
                vertex[0].rhw = 1.0f;
                const float spriteU = stripUv[0].x;
                vertex[0].u = self->uOffset + spriteU;
                vertex[0].v = v + self->vOffset;
                const float radius = static_cast<float>(self->scale.x * 0.5 + self->scale.y);
                reinterpret_cast<AnimationExecutionPolarPoint *>(&vertex[0])->Set(angle, radius);
                vertex[0].z = 0.0f;
                reinterpret_cast<StripVector &>(vertex[0]) +=
                    position +
                    reinterpret_cast<const StripVector &>(self->otherPosition) +
                    reinterpret_cast<const StripVector &>(self->translation);
                ++vertex;
            }
            {
                const StripVector &position = reinterpret_cast<const StripVector &>(self->position);
                vertex[0].color = stripWord;
                vertex[0].rhw = 1.0f;
                vertex[0].u = self->uOffset + stripUv[1].x;
                vertex[0].v = v + self->vOffset;
                const float radius = static_cast<float>(self->scale.y - self->scale.x * 0.5);
                reinterpret_cast<AnimationExecutionPolarPoint *>(&vertex[0])->Set(angle, radius);
                vertex[0].z = 0.0f;
                reinterpret_cast<StripVector &>(vertex[0]) +=
                    position +
                    reinterpret_cast<const StripVector &>(self->otherPosition) +
                    reinterpret_cast<const StripVector &>(self->translation);
                ++vertex;
            }
            v += vStep;
            angle = AddAngles(angle, angleStep);
        }
        vertex[0] = self->vertices[0];
        vertex[0].v = v + self->vOffset;
        vertex[1] = self->vertices[1];
        vertex[1].v = v + self->vOffset;
    }
    else if (mode == 13)
    {
        int count = self->integerVariables[0];
        angle = NormalizeAngle(static_cast<float>(self->rotation.z - self->rotation.x * 0.5));
        float denominator = static_cast<float>(Subtract(count, 1));
        RenderVertex *vertex = self->vertices;
        float angleStep = self->rotation.x / denominator;
        v = 0.0f;
        float vStep = static_cast<float>(self->integerVariables[1]) / denominator;
        stripWord = (stripWord & 0x8000) ? self->color2 : self->color;
        int remaining = self->integerVariables[0];
        for (int i = 0; i < remaining; ++i)
        {
            {
                const StripVector &position = reinterpret_cast<const StripVector &>(self->position);
                vertex[0].color = stripWord;
                vertex[0].rhw = 1.0f;
                const float spriteU = stripUv[0].x;
                vertex[0].u = self->uOffset + spriteU;
                vertex[0].v = v + self->vOffset;
                const float radius = static_cast<float>(self->scale.x * 0.5 + self->scale.y);
                reinterpret_cast<AnimationExecutionPolarPoint *>(&vertex[0])->Set(angle, radius);
                vertex[0].z = 0.0f;
                reinterpret_cast<StripVector &>(vertex[0]) +=
                    position +
                    reinterpret_cast<const StripVector &>(self->otherPosition) +
                    reinterpret_cast<const StripVector &>(self->translation);
                ++vertex;
            }
            {
                vertex[0].color = stripWord;
                vertex[0].rhw = 1.0f;
                vertex[0].u = self->uOffset + stripUv[1].x;
                vertex[0].v = v + self->vOffset;
                const float radius = static_cast<float>(self->scale.y - self->scale.x * 0.5);
                reinterpret_cast<AnimationExecutionPolarPoint *>(&vertex[0])->Set(angle, radius);
                vertex[0].z = 0.0f;
                reinterpret_cast<StripVector &>(vertex[0]) +=
                    reinterpret_cast<const StripVector &>(self->position) +
                    reinterpret_cast<const StripVector &>(self->otherPosition) +
                    reinterpret_cast<const StripVector &>(self->translation);
                ++vertex;
            }
            v += vStep;
            angle = AddAngles(angle, angleStep);
        }
    }
