// gameclass destructor: release every non-trivial member. gameclass embeds a lot
// of state — two 500-row score arrays, the arcade leaderboard name/time arrays,
// the sin/cos lookup vectors, an online-leaderboard client (vectors/map/http),
// four XmlSettings, and the control/username/misc strings.
gameclass::~gameclass() {
    typedef std::string Str;
    char *self = reinterpret_cast<char *>(this);

    // The named non-trivial members — the three XmlSettings, the sin/cos
    // vectors, the embedded scoreclass `sc` (which releases its own 1000-row
    // score arrays / strings / form vectors / xml), credits, arcadenames,
    // levelnames, field_5750 and field_9a88 — are destroyed implicitly in
    // reverse declaration order after this body. Only the not-yet-named
    // front-half strings are released here by hand.
    reinterpret_cast<Str *>(self + 0x108)->~Str();
    reinterpret_cast<Str *>(self + 0xd0)->~Str();
    reinterpret_cast<Str *>(self + 0xb0)->~Str();
    for (long off = 0x70; off >= 0x40; off -= 8)              // control key strings
        reinterpret_cast<Str *>(self + off)->~Str();
}
