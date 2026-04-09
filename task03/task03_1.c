STYPE
bit_reverse(STYPE value)
{
    UTYPE uvalue = (UTYPE) value;
    UTYPE ans = 0, mask = ~0;

    while (mask) {
        mask >>= 1;
        ans <<= 1;
        ans |= (uvalue & 1);
        uvalue >>= 1;
    }

    return (STYPE) ans;
}
