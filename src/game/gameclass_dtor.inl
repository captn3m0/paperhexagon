// gameclass destructor: release every non-trivial member. gameclass embeds a lot
// of state — two 500-row score arrays, the arcade leaderboard name/time arrays,
// the sin/cos lookup vectors, an online-leaderboard client (vectors/map/http),
// four XmlSettings, and the control/username/misc strings.
gameclass::~gameclass() {
    // Every non-trivial member — the control-name strings, str_b0/str_d0/
    // str_108, the three XmlSettings, the sin/cos vectors, the embedded
    // scoreclass `sc` (which releases its own 1000-row score arrays / strings /
    // form vectors / xml), credits, arcadenames, levelnames, field_5750 and
    // field_9a88 — is destroyed implicitly in reverse declaration order. The
    // 500 enemyclass slots @0x150 are trivial and were never released by the
    // original either.
}
