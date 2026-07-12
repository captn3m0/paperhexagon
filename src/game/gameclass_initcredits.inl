// Populate the credits list (std::vector<std::string> @0x5550) with the
// contributor names shown on the credits screen.
void gameclass::initcredits() {
    std::vector<std::string> &credits =
        *reinterpret_cast<std::vector<std::string> *>(reinterpret_cast<char *>(this) + 0x5550);
    credits.push_back("ADAM SALTSMAN");
    credits.push_back("ALAN HAZELDEN");
    credits.push_back("ANDI MCCLURE");
    credits.push_back("ANDY MOORE");
    credits.push_back("BENNETT FODDY");
    credits.push_back("BRANDON BOYER");
    credits.push_back("BRANDON ROTHWEILER");
    credits.push_back("BRANDON WILLIAMSON");
    credits.push_back("CHRISTIAN DE CHENU");
    credits.push_back("COLIN NORTHWAY");
    credits.push_back("DAVID DING");
    credits.push_back("IAN SNYDER");
    credits.push_back("JASPER BYRNE");
    credits.push_back("JEREMY PENNER");
    credits.push_back("JOHN POLSON");
    credits.push_back("KEVIN MESSMAN");
    credits.push_back("NAOMI CLARK");
    credits.push_back("HAYDEN SCOTT-BARON");
    credits.push_back("NICOLAI TROSHINSKY");
    credits.push_back("RUARI O'SULLIVAN");
    credits.push_back("SOPHIE HOULDEN");
    credits.push_back("STEPHEN LAVELLE");
    // The original increments a credit counter @0x5568 once per push_back.
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x5568) =
        static_cast<int>(credits.size());
}
