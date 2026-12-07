
#include "CosmoMath/Vector/Vector.h"

/* Vector2 F32 Constants */

CM_Vector2F32 CM_Vector2_ZeroF32(void)
{
    return (CM_Vector2F32){0.0f, 0.0f};
}

CM_Vector2F32 CM_Vector2_OneF32(void)
{
    return (CM_Vector2F32){1.0f, 1.0f};
}

CM_Vector2F32 CM_Vector2_UnitXF32(void)
{
    return (CM_Vector2F32){1.0f, 0.0f};
}

CM_Vector2F32 CM_Vector2_UnitYF32(void)
{
    return (CM_Vector2F32){0.0f, 1.0f};
}

CM_Vector2F32 CM_Vector2_NegativeUnitXF32(void)
{
    return (CM_Vector2F32){-1.0f, 0.0f};
}

CM_Vector2F32 CM_Vector2_NegativeUnitYF32(void)
{
    return (CM_Vector2F32){0.0f, -1.0f};
}

/* Vector2 F64 Constants */

CM_Vector2F64 CM_Vector2_ZeroF64(void)
{
    return (CM_Vector2F64){0.0, 0.0};
}

CM_Vector2F64 CM_Vector2_OneF64(void)
{
    return (CM_Vector2F64){1.0, 1.0};
}

CM_Vector2F64 CM_Vector2_UnitXF64(void)
{
    return (CM_Vector2F64){1.0, 0.0};
}

CM_Vector2F64 CM_Vector2_UnitYF64(void)
{
    return (CM_Vector2F64){0.0, 1.0};
}

CM_Vector2F64 CM_Vector2_NegativeUnitXF64(void)
{
    return (CM_Vector2F64){-1.0, 0.0};
}

CM_Vector2F64 CM_Vector2_NegativeUnitYF64(void)
{
    return (CM_Vector2F64){0.0, -1.0};
}
