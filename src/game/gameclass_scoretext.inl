// Time/score display-string helpers. All format a frame/second count as "MM:SS"
// via helpclass::twodigits. ofToString wraps mirror the original (redundant since
// twodigits already returns a string, but kept to match the binary's calls).

void gameclass::gotourl(std::string url) {
    ofLaunchBrowser(url);
}

std::string gameclass::converttotimer(int t, helpclass &h) {
    return ofToString(h.twodigits(t / 60)) + ":" + ofToString(h.twodigits(t % 60));
}

std::string gameclass::getcurrent(helpclass &h) {
    return converttotimer(current_time, h);
}

std::string gameclass::getbest(helpclass &h) {
    // besttimes[3] in hyper/arcade mode (flag @ 0x5410), besttimes[0] otherwise
    int idx = reinterpret_cast<char *>(this)[0x5410] != 0 ? 3 : 0;
    return converttotimer(besttimes[idx], h);
}

std::string gameclass::getbestmenu(int stage, helpclass &h) {
    return converttotimer(besttimes[stage], h);
}

// time remaining until the next stage, as MM:SS. Per-stage thresholds are frame
// counts (60fps): 10s/20s/30s/45s/60s; unknown stages keep the current target.
std::string gameclass::getnextlevel(helpclass &h) {
    int thresh;
    switch (cur_stage_num) {
    case 0: thresh = 600;  break;
    case 1: thresh = 1200; break;
    case 2: thresh = 1800; break;
    case 3: thresh = 2700; break;
    case 4: thresh = 3600; break;
    default: thresh = next_level_time; break;
    }
    next_level_time = thresh - current_time;
    return converttotimer(next_level_time, h);
}
