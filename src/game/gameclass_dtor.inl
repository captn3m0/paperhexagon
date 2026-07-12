// gameclass destructor: release every non-trivial member. gameclass embeds a lot
// of state — two 500-row score arrays, the arcade leaderboard name/time arrays,
// the sin/cos lookup vectors, an online-leaderboard client (vectors/map/http),
// four XmlSettings, and the control/username/misc strings.
gameclass::~gameclass() {
    typedef std::string Str;
    typedef std::vector<double> VecD;
    typedef std::vector<std::string> VecS;
    typedef std::map<std::string, std::string> Map;
    char *self = reinterpret_cast<char *>(this);

    reinterpret_cast<ofxXmlSettings *>(self + 0x9a00)->~ofxXmlSettings();
    reinterpret_cast<ofxXmlSettings *>(self + 0x9978)->~ofxXmlSettings();
    reinterpret_cast<ofxXmlSettings *>(self + 0x98f0)->~ofxXmlSettings();
    reinterpret_cast<VecD *>(self + 0x98d8)->~VecD();          // cos table
    reinterpret_cast<VecD *>(self + 0x98c0)->~VecD();          // sin table
    /* SCOPE-CUT: score — mirrors the ctor: the real ofxHttpUtils never gets
       constructed in the port (it is bigger than its original-layout slot). */
    reinterpret_cast<scoreclass *>(self + 0x5760)->~scoreclass();
    reinterpret_cast<VecS *>(self + 0x96c8)->~VecS();
    reinterpret_cast<VecS *>(self + 0x96b0)->~VecS();
    reinterpret_cast<ofxXmlSettings *>(self + 0x9608)->~ofxXmlSettings();
    reinterpret_cast<Str *>(self + 0x9a88)->~Str();
    reinterpret_cast<Str *>(self + 0x98b0)->~Str();            // username

    // two 500-row score-name arrays (stride 0x10)
    for (int i = 499; i >= 0; i--) {
        reinterpret_cast<Str *>(self + 0x76a8 + (long)i * 0x10)->~Str();
        reinterpret_cast<Str *>(self + 0x5768 + (long)i * 0x10)->~Str();
    }
    for (int i = 29; i >= 0; i--)                              // arcade leaderboard names
        reinterpret_cast<Str *>(self + 0x55c0 + (long)i * 8)->~Str();
    for (int i = 19; i >= 0; i--)                              // level/menu name strings
        reinterpret_cast<Str *>(self + 0x5458 + (long)i * 8)->~Str();

    reinterpret_cast<Str *>(self + 0x5750)->~Str();
    reinterpret_cast<VecS *>(self + 0x5550)->~VecS();     // credits list
    reinterpret_cast<Str *>(self + 0x108)->~Str();
    reinterpret_cast<Str *>(self + 0xd0)->~Str();
    reinterpret_cast<Str *>(self + 0xb0)->~Str();
    for (long off = 0x70; off >= 0x40; off -= 8)              // control key strings
        reinterpret_cast<Str *>(self + off)->~Str();
}
