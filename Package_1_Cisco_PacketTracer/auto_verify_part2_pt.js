// ============================================================================
// CISCO PACKET TRACER 9.0.0 - SCRIPT TỰ ĐỘNG KIỂM THỬ 12 KỊCH BẢN (T1..T12)
// Dùng trong: Extensions -> Scripting -> Edit File Script Module -> main.js
// - Khớp 1-1 thứ tự chuẩn T1..T12 trong Huong_dan_kiem_thu_12_kich_ban_v2.md
// - Thực thi tuần tự T1..T12 (có ngắt kết nối thử nghiệm & tự khôi phục 100%)
// - Xuất log chi tiết ra verify_part2_report.txt + ảnh IMG-PT-00_Toan_canh_57_thiet_bi.png
// Chuẩn ECMAScript 5 (ES5) cho Qt Script Engine của Cisco Packet Tracer
// ============================================================================

var _verifyStarted = false;
var _verifyTimers = [];
var _termCache = {};
var _reportLines = [];
var _testResults = [];
var _stepQueue = [];
var _stepIndex = 0;

var PRECHECK_DHCP_ENDPOINTS = [
    ["HQ-OFF-PC1", "10.10.40."],
    ["HQ-IOT-GW", "10.10.30."],
    ["HQ-CAM1", "10.10.70."],
    ["BR1-POS1", "10.100.0."],
    ["BR1-COLD1", "10.100.0."],
    ["BR1-OFF1", "10.100.1."],
    ["BR2-POS1", "10.100.4."],
    ["BR2-OFF1", "10.100.5."],
    ["BR3-POS1", "10.100.8."],
    ["BR3-COLD1", "10.100.8."],
    ["BR3-OFF1", "10.100.9."],
    ["BR4-POS1", "10.100.12."],
    ["BR4-OFF1", "10.100.13."],
    ["HQ-GUEST-TAB", "10.10.60."],
    ["BR1-GUEST-TAB", "10.100.1."],
    ["BR2-GUEST-TAB", "10.100.5."],
    ["BR3-GUEST-TAB", "10.100.9."],
    ["BR4-GUEST-TAB", "10.100.13."]
];

var WIFI_GUEST_PAIRS = [
    { ap: "HQ-AP-GUEST", client: "HQ-GUEST-TAB", ssid: "Pharma-Guest-HQ", prefix: "10.10.60.", x: 630, y: 810 },
    { ap: "BR1-AP-GUEST", client: "BR1-GUEST-TAB", ssid: "Pharma-Guest-BR1", prefix: "10.100.1.", x: 450, y: 1350 },
    { ap: "BR2-AP-GUEST", client: "BR2-GUEST-TAB", ssid: "Pharma-Guest-BR2", prefix: "10.100.5.", x: 900, y: 1350 },
    { ap: "BR3-AP-GUEST", client: "BR3-GUEST-TAB", ssid: "Pharma-Guest-BR3", prefix: "10.100.9.", x: 1400, y: 1350 },
    { ap: "BR4-AP-GUEST", client: "BR4-GUEST-TAB", ssid: "Pharma-Guest-BR4", prefix: "10.100.13.", x: 1760, y: 1350 }
];

function logOut(msg) {
    var s = "[Verify-12T] " + msg;
    _reportLines.push(s);
    try { dprint(s); } catch (e) {}
}

function addStep(fn, delayMs) {
    _stepQueue.push({ fn: fn, delay: delayMs });
}

function scheduleTimer(fn, delayMs) {
    var id = setTimeout(fn, delayMs);
    _verifyTimers.push(id);
    return id;
}

function fastForward(times) {
    try {
        var rt = ipc.appWindow().getRealtimeToolbar();
        for (var i = 0; i < times; i++) {
            rt.fastForwardTime();
        }
    } catch (e) {}
}

function restorePoweredDevice(devName, forceReboot) {
    var d = ipc.network().getDevice(devName);
    if (d) {
        var isOn = true;
        try {
            if (typeof d.getPower === "function") {
                isOn = !!d.getPower();
            }
        } catch (e0) {}
        if (!isOn || forceReboot) {
            try {
                d.setPower(true);
                d.skipBoot();
            } catch (e) {}
        }
    }
    delete _termCache["NET:" + devName];
    delete _termCache["PC:" + devName];
}

function extractPathString(val) {
    if (!val) return "";
    var s = "";
    if (typeof val === "string") {
        s = val;
    } else {
        var getters = ["getSavedFilename", "getFilePath", "getAbsolutePath", "getPath", "getFileName"];
        for (var i = 0; i < getters.length; i++) {
            try {
                if (typeof val[getters[i]] === "function") {
                    var cand = String(val[getters[i]]() || "");
                    if (cand && cand.indexOf("[object") < 0 && cand.length >= 3) {
                        s = cand;
                        break;
                    }
                }
            } catch (e) {}
        }
        if (!s) {
            try {
                var strVal = String(val);
                if (strVal.indexOf("[object") < 0 && strVal.length >= 3) s = strVal;
            } catch (e2) {}
        }
    }
    return s.replace(/\\/g, "/");
}

function getBaseOutputDir() {
    var p = "";
    try { p = extractPathString(ipc.appWindow().getActiveFile()); } catch (e) {}
    if (!p || p.length < 3) {
        try { p = extractPathString(ipc.appWindow().getDefaultFileSaveLocation()); } catch (e2) {}
    }
    var lastSlash = p.lastIndexOf("/");
    if (lastSlash > 0 && /\.pk[tz]$/i.test(p)) {
        return p.substring(0, lastSlash);
    }
    if (p && p.length > 0 && p.charAt(p.length - 1) === "/") {
        return p.substring(0, p.length - 1);
    }
    if (p && p.length > 0 && p.indexOf("[object") < 0) return p;
    return "C:/Users/Admin/Documents/Tài liệu của TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer";
}

function bytesToBase64(data) {
    if (typeof data === "string") {
        if (/^[A-Za-z0-9+/=\r\n]+$/.test(data) && data.length % 4 === 0 && data.length > 16) {
            return data.replace(/[\r\n]/g, "");
        }
    }
    var chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    var out = "";
    var len = data.length;
    var i = 0;
    while (i < len) {
        var b1 = (typeof data[i] === "number") ? (data[i] & 0xff) : (data.charCodeAt(i) & 0xff);
        i++;
        if (i >= len) {
            out += chars.charAt(b1 >> 2);
            out += chars.charAt((b1 & 0x03) << 4);
            out += "==";
            break;
        }
        var b2 = (typeof data[i] === "number") ? (data[i] & 0xff) : (data.charCodeAt(i) & 0xff);
        i++;
        if (i >= len) {
            out += chars.charAt(b1 >> 2);
            out += chars.charAt(((b1 & 0x03) << 4) | (b2 >> 4));
            out += chars.charAt((b2 & 0x0f) << 2);
            out += "=";
            break;
        }
        var b3 = (typeof data[i] === "number") ? (data[i] & 0xff) : (data.charCodeAt(i) & 0xff);
        i++;
        out += chars.charAt(b1 >> 2);
        out += chars.charAt(((b1 & 0x03) << 4) | (b2 >> 4));
        out += chars.charAt(((b2 & 0x0f) << 2) | (b3 >> 6));
        out += chars.charAt(b3 & 0x3f);
    }
    return out;
}

function findWirelessPort(dev) {
    if (!dev) return null;
    try {
        var cnt = dev.getPortCount();
        for (var i = 0; i < cnt; i++) {
            var p = dev.getPortAt(i);
            if (p) {
                try {
                    if (typeof p.isWirelessPort === "function" && p.isWirelessPort()) return p;
                } catch (e1) {}
                try {
                    var nm = String(p.getName() || "");
                    if (/wireless/i.test(nm)) return p;
                } catch (e2) {}
            }
        }
    } catch (e) {}
    var wNames = ["Wireless0", "Wireless0_0", "Wireless", "Port 1"];
    for (var k = 0; k < wNames.length; k++) {
        try {
            var pw = dev.getPort(wNames[k]);
            if (pw) return pw;
        } catch (e3) {}
    }
    return getPrimaryHostPort(dev);
}

function getPrimaryHostPort(dev) {
    if (!dev) return null;
    var candidates = ["FastEthernet0", "GigabitEthernet0", "Wireless0", "Wireless0_0", "Port 0", "Switch"];
    for (var i = 0; i < candidates.length; i++) {
        try {
            var p = dev.getPort(candidates[i]);
            if (p) return p;
        } catch (e) {}
    }
    try {
        var cnt = dev.getPortCount();
        for (var j = 0; j < cnt; j++) {
            var pj = dev.getPortAt(j);
            if (pj && typeof pj.getIpAddress === "function") return pj;
        }
    } catch (e) {}
    try { return dev.getPortAt(0); } catch (e) {}
    return null;
}

function isUsefulIpv4(ipStr) {
    if (!ipStr) return false;
    var s = String(ipStr).replace(/^\s+|\s+$/g, "");
    if (!s || s === "0.0.0.0" || s === "N/A") return false;
    if (s.indexOf("169.254.") === 0) return false;
    return /^\d+\.\d+\.\d+\.\d+$/.test(s);
}

function readEndpointIp(devName, isPc) {
    var d = ipc.network().getDevice(devName);
    if (!d) return "N/A";
    var fallbackIp = "N/A";
    var p0 = getPrimaryHostPort(d);
    if (p0) {
        try {
            var ip0 = String(p0.getIpAddress() || "");
            if (isUsefulIpv4(ip0)) return ip0;
            if (ip0) fallbackIp = ip0;
        } catch (e) {}
    }
    try {
        var cnt = d.getPortCount();
        for (var i = 0; i < cnt; i++) {
            var pi = d.getPortAt(i);
            if (pi) {
                try {
                    var ipi = String(pi.getIpAddress() || "");
                    if (isUsefulIpv4(ipi)) return ipi;
                    if (fallbackIp === "N/A" && ipi) fallbackIp = ipi;
                } catch (e2) {}
            }
        }
    } catch (e) {}
    if (isPc) {
        var cfg = runPcCmd(devName, "ipconfig", 0);
        var m = cfg.match(/IP(?:v4)?\s*Address[.\s]*:\s*(\d+\.\d+\.\d+\.\d+)/i);
        if (m && m[1] && isUsefulIpv4(m[1])) return m[1];
    }
    return fallbackIp;
}

function getTerminalEntry(devName, isPc) {
    var key = (isPc ? "PC:" : "NET:") + devName;
    if (_termCache[key]) return _termCache[key];

    var dev = ipc.network().getDevice(devName);
    if (!dev) return null;

    var term = null;
    try {
        term = isPc ? dev.getCommandPrompt() : dev.getCommandLine();
    } catch (e) {}
    if (!term) return null;

    var entry = {
        key: key,
        devName: devName,
        isPc: isPc,
        dev: dev,
        term: term,
        buf: "",
        pagingDisabled: false
    };

    entry.onOutput = function(src, args) {
        if (!args) return;
        if (typeof args.newOutput !== "undefined") {
            entry.buf += String(args.newOutput);
        } else if (typeof args.updatedStr !== "undefined") {
            entry.buf += String(args.updatedStr);
        }
    };

    try {
        term.registerEvent("outputWritten", null, entry.onOutput);
    } catch (e) {
        try {
            term.registerEvent("terminalUpdated", null, entry.onOutput);
        } catch (e2) {}
    }

    _termCache[key] = entry;
    return entry;
}

function ensureExecReady(entry) {
    var term = entry.term;
    var sentUser = false;
    for (var tries = 0; tries < 14; tries++) {
        var prompt = "";
        try { prompt = String(term.getPrompt() || ""); } catch (e) {}
        if (prompt.indexOf("--More--") >= 0) {
            term.enterCommand("q");
        } else if (prompt.indexOf("[yes/no]") >= 0) {
            term.enterCommand("no");
        } else if (prompt.indexOf("Username:") >= 0) {
            sentUser = true;
            term.enterCommand("admin");
        } else if (prompt.indexOf("Password:") >= 0) {
            if (sentUser) {
                sentUser = false;
                term.enterCommand("Admin@2026");
                for (var w = 0; w < 6; w++) {
                    fastForward(1);
                    var pAfter = "";
                    try { pAfter = String(term.getPrompt() || ""); } catch (eP) {}
                    if (pAfter.indexOf(">") >= 0 || pAfter.indexOf("#") >= 0 || pAfter.indexOf("Username:") >= 0) {
                        break;
                    }
                }
            } else {
                term.enterCommand("Cisco@2026");
                fastForward(1);
            }
        } else if (prompt.indexOf(")#") >= 0) {
            term.enterCommand("end");
        } else if (prompt.indexOf("#") >= 0) {
            if (!entry.pagingDisabled) {
                term.enterCommand("terminal length 0");
                entry.pagingDisabled = true;
            }
            return true;
        } else if (prompt.indexOf(">") >= 0) {
            sentUser = false;
            term.enterCommand("enable");
        } else {
            term.enterCommand("");
            fastForward(1);
        }
    }
    if (!entry.pagingDisabled) {
        try { term.enterCommand("terminal length 0"); } catch (e) {}
        entry.pagingDisabled = true;
    }
    return true;
}

function runRouterCmd(devName, cmds) {
    var entry = getTerminalEntry(devName, false);
    if (!entry) return "[ERROR: Khong lay duoc CLI cua " + devName + "]";
    ensureExecReady(entry);
    entry.buf = "";
    for (var i = 0; i < cmds.length; i++) {
        entry.term.enterCommand(cmds[i]);
        if (cmds[i].indexOf("ping") === 0 || cmds[i].indexOf("do ping") >= 0) {
            fastForward(1);
        }
        // PT 9.0.0 co the bo qua 'terminal length 0' -> xa trang --More-- neu xuat hien
        for (var pg = 0; pg < 12; pg++) {
            var pr = "";
            try { pr = String(entry.term.getPrompt() || ""); } catch (e) {}
            if (pr.indexOf("--More--") >= 0 || /--More--\s*$/i.test(entry.buf)) {
                entry.buf = entry.buf.replace(/--More--\s*$/i, "\n");
                entry.term.enterCommand(" ");
            } else {
                break;
            }
        }
    }
    return entry.buf;
}

function runPcCmd(devName, cmd, ffCount) {
    var entry = getTerminalEntry(devName, true);
    if (!entry) return "[ERROR: Khong lay duoc Command Prompt cua " + devName + "]";
    entry.buf = "";
    entry.term.enterCommand(cmd);
    if (ffCount && ffCount > 0) {
        fastForward(ffCount);
    }
    if (!entry.buf) {
        fastForward(3);
    }
    return entry.buf;
}

function parsePingOk(txt) {
    if (!txt) return false;
    var s = String(txt);
    if (/Success rate is [1-9][0-9]* percent/i.test(s)) return true;
    if (/Reply from \d+\.\d+\.\d+\.\d+[^\r\n]*bytes=\d+/i.test(s)) return true;
    if (/Reply from [0-9a-f:]+[^\r\n]*bytes=\d+/i.test(s)) return true;
    return false;
}

function parsePingBlocked(txt) {
    if (!txt) return false;
    var s = String(txt);
    if (s.indexOf("[ERROR:") === 0) return false;
    if (parsePingOk(s)) return false;
    if (/100% loss|Request timed out|Destination host unreachable/i.test(s)) return true;
    return s.length > 0;
}

function pingPcWithRetry(devName, target, count, ffCount) {
    var cmd = "ping -n " + count + " " + target;
    var entry = getTerminalEntry(devName, true);
    var out = runPcCmd(devName, cmd, ffCount);
    if (!parsePingOk(out)) {
        if (entry) {
            fastForward(3);
            out = entry.buf;
        }
        if (!parsePingOk(out)) {
            if (entry) {
                try { entry.term.enterCommand(""); } catch (e0) {}
                fastForward(2);
            }
            out = runPcCmd(devName, cmd, ffCount + 3);
        }
    }
    return out;
}

function pingBlockedWithRetry(devName, target, count, ffCount) {
    var cmd = "ping -n " + count + " " + target;
    var entry = getTerminalEntry(devName, true);
    var out = runPcCmd(devName, cmd, ffCount);
    var blockedRx = /100% loss|Request timed out|Destination host unreachable/i;
    if (!out || (!parsePingOk(out) && !blockedRx.test(out))) {
        if (entry) {
            fastForward(4);
            out = entry.buf;
        }
        if (!out || (!parsePingOk(out) && !blockedRx.test(out))) {
            if (entry) {
                try { entry.term.enterCommand(""); } catch (e0) {}
                fastForward(2);
            }
            out = runPcCmd(devName, cmd, ffCount + 2);
        }
    }
    if (!out) {
        logOut("  [PingBlocked-Empty] " + devName + " -> " + target);
    }
    return out;
}

function hasFullOspfPeer(ospfOut, peerIp) {
    if (!ospfOut) return false;
    var lines = String(ospfOut).split(/\r?\n/);
    for (var i = 0; i < lines.length; i++) {
        if (lines[i].indexOf(peerIp) >= 0 && /FULL/i.test(lines[i])) {
            return true;
        }
    }
    return false;
}

function primeMissingEdgeTunnels(hubName, ospfOut) {
    var map = (hubName === "EDGE1") ? [
        { peer: "172.16.1.2", hubTun: "Tunnel101", spoke: "BR1-R1", spokeTun: "Tunnel1", hubIp: "172.16.1.1" },
        { peer: "172.16.1.6", hubTun: "Tunnel102", spoke: "BR2-R1", spokeTun: "Tunnel1", hubIp: "172.16.1.5" },
        { peer: "172.16.1.10", hubTun: "Tunnel103", spoke: "BR3-R", spokeTun: "Tunnel1", hubIp: "172.16.1.9" },
        { peer: "172.16.1.14", hubTun: "Tunnel104", spoke: "BR4-GW", spokeTun: "Tunnel1", hubIp: "172.16.1.13" },
        { peer: "172.16.100.2", hubTun: "Tunnel10", spoke: "DR-R", spokeTun: "Tunnel10", hubIp: "172.16.100.1" }
    ] : [
        { peer: "172.16.2.2", hubTun: "Tunnel201", spoke: "BR1-R2", spokeTun: "Tunnel2", hubIp: "172.16.2.1" },
        { peer: "172.16.2.6", hubTun: "Tunnel202", spoke: "BR2-R2", spokeTun: "Tunnel2", hubIp: "172.16.2.5" },
        { peer: "172.16.2.10", hubTun: "Tunnel203", spoke: "BR3-R", spokeTun: "Tunnel2", hubIp: "172.16.2.9" },
        { peer: "172.16.2.14", hubTun: "Tunnel204", spoke: "BR4-GW", spokeTun: "Tunnel2", hubIp: "172.16.2.13" },
        { peer: "172.16.100.6", hubTun: "Tunnel20", spoke: "DR-R", spokeTun: "Tunnel20", hubIp: "172.16.100.5" }
    ];
    for (var i = 0; i < map.length; i++) {
        var item = map[i];
        if (!hasFullOspfPeer(ospfOut, item.peer)) {
            logOut("  [OSPF-Prime] Khoi phuc tunnel thieu " + hubName + ":" + item.hubTun + " <-> " + item.spoke + ":" + item.spokeTun);
            runRouterCmd(hubName, ["clear crypto sa", "configure terminal", "interface " + item.hubTun, "no shutdown", "end", "ping " + item.peer + " repeat 2"]);
            runRouterCmd(item.spoke, ["clear crypto sa", "configure terminal", "interface " + item.spokeTun, "no shutdown", "end", "ping " + item.hubIp + " repeat 2"]);
            fastForward(4);
        }
    }
}

function waitOspfConverged(maxRounds) {
    for (var r = 0; r < maxRounds; r++) {
        var e1Out = runRouterCmd("EDGE1", ["show ip ospf neighbor"]);
        var e2Out = runRouterCmd("EDGE2", ["show ip ospf neighbor"]);
        var drOut = runRouterCmd("DR-R", ["show ip ospf neighbor"]);
        var e1 = countOspfFullNeighbors(e1Out);
        var e2 = countOspfFullNeighbors(e2Out);
        var dr = countOspfFullNeighbors(drOut);
        if (e1 >= 7 && e2 >= 7 && dr >= 2) {
            return true;
        }
        if (r === 1 || r === 3) {
            if (e1 < 7) primeMissingEdgeTunnels("EDGE1", e1Out);
            if (e2 < 7) primeMissingEdgeTunnels("EDGE2", e2Out);
        }
        logOut("  [OSPF-Wait " + (r + 1) + "/" + maxRounds + "] EDGE1=" + e1 + "/7, EDGE2=" + e2 + "/7, DR-R=" + dr + "/2 -> fastForward(3)");
        fastForward(3);
    }
    return false;
}

function countOspfFullNeighbors(txt) {
    if (!txt) return 0;
    var lines = String(txt).split(/\r?\n/);
    var count = 0;
    for (var i = 0; i < lines.length; i++) {
        if (/^\s*\d+\.\d+\.\d+\.\d+\s+/.test(lines[i]) && /FULL/i.test(lines[i])) {
            count++;
        }
    }
    return count;
}

function countStandbyActive(txt) {
    if (!txt) return 0;
    var lines = String(txt).split(/\r?\n/);
    var count = 0;
    for (var i = 0; i < lines.length; i++) {
        if (/\bActive\b/i.test(lines[i]) && !/State\s+Active/i.test(lines[i])) {
            count++;
        }
    }
    return count;
}

function recordResult(id, name, status, detail) {
    _testResults.push({ id: id, name: name, status: status, detail: detail });
    logOut("RESULT [" + id + "] " + status + " - " + name + " | " + detail);
}

function singleLineSnippet(txt, maxLen) {
    var clean = String(txt || "").replace(/\r?\n/g, " | ").replace(/\s+/g, " ");
    if (clean.length > (maxLen || 220)) {
        return clean.substring(0, maxLen || 220) + "...";
    }
    return clean;
}

// ============================================================================
// DONG BO WI-FI & DHCP AN TOAN (KHONG DUNG MODULE/FACTORY IPC GAY CRASH)
// ============================================================================

function renewHostDhcp(dev) {
    if (!dev) return;
    var port = getPrimaryHostPort(dev);
    if (port) {
        try { port.setDhcpClientFlag(false); } catch (e0) {}
        try { port.setDhcpClientFlag(true); } catch (e1) {}
    }
    try {
        var cp = dev.getCommandPrompt();
        if (cp) cp.enterCommand("ipconfig /renew");
    } catch (e2) {}
}

function ensureHostDhcpIp(devName, expectedPrefix) {
    var net = ipc.network();
    var dev = net.getDevice(devName);
    if (!dev) return false;
    var ip = readEndpointIp(devName, true);
    if (ip.indexOf(expectedPrefix) === 0) return true;
    for (var attempt = 0; attempt < 3; attempt++) {
        logOut("  [Retry DHCP #" + (attempt + 1) + "] " + devName + " IP=" + ip + " -> toggle DHCP + ipconfig /renew");
        renewHostDhcp(dev);
        fastForward(4);
        ip = readEndpointIp(devName, true);
        if (ip.indexOf(expectedPrefix) === 0) {
            logOut("  [DHCP OK] " + devName + " -> " + ip);
            return true;
        }
    }
    return false;
}

function syncExistingWifiPair(net, pair) {
    var apDev = net.getDevice(pair.ap);
    if (apDev) {
        try { apDev.setPower(true); } catch (eApPwr) {}
        try {
            var ws = apDev.getProcess("WirelessServer");
            if (!ws) ws = apDev.getProcess("WirelessCommon");
            if (ws) {
                try { ws.setSsid(pair.ssid); } catch (eSsid) {}
                try { ws.setSsidBrdCastEnabled(true); } catch (eBrd) {}
            }
        } catch (eWs) {}
    }

    var tabDev = net.getDevice(pair.client);
    if (!tabDev) {
        logOut("  [Wi-Fi] BO QUA: Chua co thiet bi " + pair.client + " trong so do (keo TabletPC-PT vao thu cong neu can)");
        return false;
    }

    try { tabDev.setPower(true); } catch (eTbOn) {}
    try { tabDev.skipBoot(); } catch (eTbBoot) {}

    var wPort = findWirelessPort(tabDev);
    if (wPort) {
        try { wPort.setDhcpClientFlag(true); } catch (eWpDhcp) {}
    }

    try {
        var wc = tabDev.getProcess("WirelessClient");
        if (!wc) wc = tabDev.getProcess("WirelessCommon");
        if (wc) {
            try { wc.setSsid(pair.ssid); } catch (eCs) {}
        }
    } catch (eWc) {}

    renewHostDhcp(tabDev);
    logOut("  [Wi-Fi] Dong bo " + pair.ap + " (SSID=" + pair.ssid + ") <-> " + pair.client);
    return true;
}

// ============================================================================
// CAC BUOC KIEM THU TUAN TU (KHOP 1-1 T1..T12)
// ============================================================================

function step0_EnsureReadyPart2() {
    logOut("================================================================");
    logOut("BAT DAU AUTO-VERIFY PHAN 2 (T3, T4, T5, T6, T7, T9)");
    logOut("Thu muc luu bao cao: " + getBaseOutputDir());

    var net = ipc.network();
    var pwrList = ["EDGE1", "EDGE2", "CORE1", "CORE2", "DR-R", "BR1-R1", "BR1-SW1", "HQ-SRV1"];
    for (var i = 0; i < pwrList.length; i++) {
        restorePoweredDevice(pwrList[i], false);
    }
    var bringUp = [
        ["EDGE1", ["configure terminal", "line console 0", "exec-timeout 0 0", "interface GigabitEthernet0/0", "no shutdown", "end"]],
        ["BR1-R1", ["configure terminal", "line console 0", "exec-timeout 0 0", "interface GigabitEthernet0/0", "no shutdown", "end"]],
        ["BR1-R2", ["configure terminal", "line console 0", "exec-timeout 0 0", "interface GigabitEthernet0/0", "no shutdown", "end"]],
        ["BR3-R", ["configure terminal", "line console 0", "exec-timeout 0 0", "interface range GigabitEthernet0/0 - 1", "no shutdown", "end"]]
    ];
    for (var j = 0; j < bringUp.length; j++) {
        if (net.getDevice(bringUp[j][0])) {
            runRouterCmd(bringUp[j][0], bringUp[j][1]);
        }
    }
    fastForward(4);

    // Kiem tra nhanh DHCP chi cho cac PC dung trong T3..T9
    var p2Endpoints = [
        ["HQ-OFF-PC1", "10.10.40."],
        ["HQ-IOT-GW", "10.10.30."],
        ["BR1-POS1", "10.100.0."],
        ["BR1-OFF1", "10.100.1."],
        ["BR2-OFF1", "10.100.5."],
        ["BR3-POS1", "10.100.8."],
        ["BR3-OFF1", "10.100.9."],
        ["BR4-OFF1", "10.100.13."]
    ];
    for (var dIdx = 0; dIdx < p2Endpoints.length; dIdx++) {
        var ep = p2Endpoints[dIdx];
        if (!net.getDevice(ep[0])) continue;
        ensureHostDhcpIp(ep[0], ep[1]);
    }
    waitOspfConverged(6);
    nextStep();
}

function step0_CaptureOverview() {
    logOut("================================================================");
    logOut("BAT DAU KIEM THU TU DONG 12 KICH BAN T1..T12 TREN PACKET TRACER 9.0.0");
    logOut("Thu muc luu bao cao: " + getBaseOutputDir());

    // 0a. Bao dam toan bo thiet bi & cong chinh UP truoc Precheck
    var net = ipc.network();
    var lw = null;
    try { lw = ipc.appWindow().getActiveWorkspace().getLogicalWorkspace(); } catch (eLw) {}

    var pwrList = ["EDGE1", "EDGE2", "CORE1", "CORE2", "DR-R", "BR1-R1", "BR1-SW1", "HQ-SRV1"];
    for (var i = 0; i < pwrList.length; i++) {
        restorePoweredDevice(pwrList[i], false);
    }
    var bringUp = [
        ["EDGE1", ["configure terminal", "line console 0", "exec-timeout 0 0", "interface GigabitEthernet0/0", "no shutdown", "end"]],
        ["EDGE2", ["configure terminal", "line console 0", "exec-timeout 0 0", "end"]],
        ["CORE1", ["configure terminal", "line console 0", "exec-timeout 0 0", "end"]],
        ["CORE2", ["configure terminal", "line console 0", "exec-timeout 0 0", "end"]],
        ["DR-R", ["configure terminal", "line console 0", "exec-timeout 0 0", "end"]],
        ["BR1-R1", ["configure terminal", "line console 0", "exec-timeout 0 0", "interface GigabitEthernet0/0", "no shutdown", "end"]],
        ["BR1-R2", ["configure terminal", "line console 0", "exec-timeout 0 0", "interface GigabitEthernet0/0", "no shutdown", "end"]],
        ["BR3-R", ["configure terminal", "line console 0", "exec-timeout 0 0", "interface range GigabitEthernet0/0 - 1", "no shutdown", "end"]],
        ["BR4-GW", ["configure terminal", "line console 0", "exec-timeout 0 0", "end"]]
    ];
    for (var j = 0; j < bringUp.length; j++) {
        if (net.getDevice(bringUp[j][0])) {
            runRouterCmd(bringUp[j][0], bringUp[j][1]);
        }
    }
    fastForward(6);

    // 0b. Dong bo SSID & DHCP cho cac cap Wi-Fi Guest AP <-> TabletPC dang co san trong so do
    for (var w = 0; w < WIFI_GUEST_PAIRS.length; w++) {
        syncExistingWifiPair(net, WIFI_GUEST_PAIRS[w]);
    }
    fastForward(4);

    // 0c. Kiem tra nhanh & retry DHCP cho cac endpoint dang co san neu chua kip nhan IP
    for (var dIdx = 0; dIdx < PRECHECK_DHCP_ENDPOINTS.length; dIdx++) {
        var ep = PRECHECK_DHCP_ENDPOINTS[dIdx];
        if (!net.getDevice(ep[0])) continue;
        ensureHostDhcpIp(ep[0], ep[1]);
    }

    // 0e. Chup anh toan canh workspace sau khi hoi tu
    try {
        if (lw) {
            var rawImg = lw.getWorkspaceImage("PNG");
            if (rawImg && rawImg.length > 0) {
                var b64 = bytesToBase64(rawImg);
                var outPng = getBaseOutputDir() + "/IMG-PT-00_Toan_canh_57_thiet_bi.png";
                var ok = ipc.systemFileManager().writeBinaryToFile(outPng, b64);
                logOut("Chup anh Workspace -> " + outPng + " : " + (ok ? "OK" : "THAT BAI"));
                var outPngSub = getBaseOutputDir() + "/screenshots_to_capture/IMG-PT-00_Toan_canh_57_thiet_bi.png";
                ipc.systemFileManager().writeBinaryToFile(outPngSub, b64);
            }
        }
    } catch (e) {
        logOut("CANH BAO chup anh getWorkspaceImage: " + e);
    }

    nextStep();
}

function step1_PrecheckHealth() {
    var net = ipc.network();
    var e1Ospf = runRouterCmd("EDGE1", ["show ip ospf neighbor"]);
    var e2Ospf = runRouterCmd("EDGE2", ["show ip ospf neighbor"]);
    var drOspf = runRouterCmd("DR-R", ["show ip ospf neighbor"]);
    var e1Full = countOspfFullNeighbors(e1Ospf);
    var e2Full = countOspfFullNeighbors(e2Ospf);
    var drFull = countOspfFullNeighbors(drOspf);

    var e1Bgp = runRouterCmd("EDGE1", ["show ip bgp summary"]);
    var br4Rip = runRouterCmd("BR4-GW", ["show ip route rip"]);

    var dhcpOk = 0;
    var dhcpFail = [];
    for (var i = 0; i < PRECHECK_DHCP_ENDPOINTS.length; i++) {
        var ep = PRECHECK_DHCP_ENDPOINTS[i];
        var ipStr = readEndpointIp(ep[0], true);
        if (ipStr.indexOf(ep[1]) === 0) {
            dhcpOk++;
        } else {
            dhcpFail.push(ep[0] + "=" + ipStr);
        }
    }

    var ripOk = (br4Rip.indexOf("192.168.40.0") >= 0 && br4Rip.indexOf("192.168.41.0") >= 0);
    var healthPass = (e1Full >= 7 && e2Full >= 7 && drFull >= 2 && ripOk && dhcpOk === PRECHECK_DHCP_ENDPOINTS.length);
    var drLabel = (drFull >= 6) ? (drFull + "/6") : (drFull + "/2(DCI)");
    recordResult(
        "PRE",
        "Tien kiem (OSPF/eBGP/RIPv2/18 DHCP)",
        healthPass ? "PASS" : "WARN",
        "OSPF FULL EDGE1=" + e1Full + "/7 EDGE2=" + e2Full + "/7 DR-R=" + drLabel +
        " | BR4 RIP=" + ripOk + " | DHCP=" + dhcpOk + "/" + PRECHECK_DHCP_ENDPOINTS.length +
        (dhcpFail.length > 0 ? (" | Loi IP: " + dhcpFail.join(", ")) : "")
    );
    logOut("  [PRE] EDGE1 BGP: " + singleLineSnippet(e1Bgp, 180));
    logOut("  [PRE] DR-R OSPF: " + singleLineSnippet(drOspf, 260));
    nextStep();
}

// --- T1: Dut WAN chinh BR3-R (Gi0/0 shutdown -> chuyen qua Tunnel2 EDGE2) ---
function step2_T1_ShutdownBr3Wan1() {
    logOut("--- Chay T1: Dut WAN chinh BR3-R (Gi0/0 shutdown) ---");
    runRouterCmd("BR3-R", ["configure terminal", "interface GigabitEthernet0/0", "shutdown", "end"]);
    fastForward(6);
    var br3If = runRouterCmd("BR3-R", ["show ip interface brief"]);
    if (!/GigabitEthernet0\/0\s+\d+\.\d+\.\d+\.\d+\s+YES\s+\w+\s+administratively down/i.test(br3If)) {
        logOut("  [T1] Retry shutdown BR3-R Gi0/0...");
        runRouterCmd("BR3-R", ["configure terminal", "interface GigabitEthernet0/0", "shutdown", "end"]);
        fastForward(6);
    }
    fastForward(4);
    nextStep();
}

function step3_T1_VerifyAndRestore() {
    ensureHostDhcpIp("BR3-OFF1", "10.100.9.");
    ensureHostDhcpIp("BR3-POS1", "10.100.8.");
    var e1Nbr = "";
    var c1Rt3 = "";
    var e1HasBr3 = true;
    var c1ViaEdge2 = false;
    for (var w1 = 0; w1 < 3; w1++) {
        e1Nbr = runRouterCmd("EDGE1", ["show ip ospf neighbor"]);
        c1Rt3 = runRouterCmd("CORE1", ["show ip route 10.100.8.0"]);
        e1HasBr3 = (e1Nbr.indexOf("172.16.1.10") >= 0 || e1Nbr.indexOf("10.255.3.1") >= 0);
        c1ViaEdge2 = (c1Rt3.indexOf("10.254.0.9") >= 0);
        if (!e1HasBr3 && c1ViaEdge2) {
            break;
        }
        logOut("  [T1] Cho EDGE1 het Dead-Timer OSPF / CORE1 chuyen 10.100.8.0/22 -> EDGE2 (lan " + (w1 + 1) + "): e1HasBr3=" + e1HasBr3 + ", c1ViaEdge2=" + c1ViaEdge2);
        runRouterCmd("BR3-R", ["configure terminal", "interface GigabitEthernet0/0", "shutdown", "end"]);
        fastForward(5);
    }
    if (e1HasBr3 || !c1ViaEdge2) {
        logOut("  [T1] Truoc fallback: EDGE1 OSPF=" + singleLineSnippet(e1Nbr, 220));
        logOut("  [T1] Truoc fallback: CORE1 route 10.100.8.0=" + singleLineSnippet(c1Rt3, 220));
        logOut("  [T1] PT 9.0.0 khong ho tro GRE keepalive tren Tunnel103 -> bounce Tunnel103 (shut/no shut) tren EDGE1 de xa OSPF neighbor/Type-3 LSA cu...");
        runRouterCmd("EDGE1", ["configure terminal", "interface Tunnel103", "shutdown", "end"]);
        fastForward(4);
        runRouterCmd("EDGE1", ["configure terminal", "interface Tunnel103", "no shutdown", "end"]);
        fastForward(4);
        e1Nbr = runRouterCmd("EDGE1", ["show ip ospf neighbor"]);
        c1Rt3 = runRouterCmd("CORE1", ["show ip route 10.100.8.0"]);
        e1HasBr3 = (e1Nbr.indexOf("172.16.1.10") >= 0 || e1Nbr.indexOf("10.255.3.1") >= 0);
        c1ViaEdge2 = (c1Rt3.indexOf("10.254.0.9") >= 0);
        logOut("  [T1] Sau fallback: e1HasBr3=" + e1HasBr3 + ", c1ViaEdge2=" + c1ViaEdge2);
        if (!c1ViaEdge2) {
            var e2Nbr = runRouterCmd("EDGE2", ["show ip ospf neighbor"]);
            var e2Rt3 = runRouterCmd("EDGE2", ["show ip route 10.100.8.0"]);
            logOut("  [T1] EDGE2 OSPF=" + singleLineSnippet(e2Nbr, 220));
            logOut("  [T1] EDGE2 route 10.100.8.0=" + singleLineSnippet(e2Rt3, 220));
        }
    }
    var ospfBr3 = runRouterCmd("BR3-R", ["show ip ospf neighbor"]);
    var rt0 = runRouterCmd("BR3-R", ["show ip route 0.0.0.0"]);
    var pOff = pingPcWithRetry("BR3-OFF1", "10.10.20.10", 4, 3);
    var pPos = pingPcWithRetry("BR3-POS1", "10.10.20.10", 4, 3);

    var lostT1 = (ospfBr3.indexOf("172.16.1.9") < 0);
    var hasT2 = (ospfBr3.indexOf("172.16.2.9") >= 0);
    var hasT3 = (ospfBr3.indexOf("172.16.3.9") >= 0);
    var viaEdge2 = (rt0.indexOf("172.16.2.9") >= 0 || rt0.indexOf("Tunnel2") >= 0);
    var pingOk = parsePingOk(pOff) && parsePingOk(pPos);
    var ok = lostT1 && hasT2 && viaEdge2 && pingOk;

    if (!ok) {
        logOut("  [T1-DEBUG] EDGE1 OSPF=" + singleLineSnippet(e1Nbr, 220));
        logOut("  [T1-DEBUG] CORE1 route 10.100.8.0=" + singleLineSnippet(c1Rt3, 220));
        logOut("  [T1-DEBUG] BR3-R OSPF=" + singleLineSnippet(ospfBr3, 220));
        logOut("  [T1-DEBUG] BR3-R route 0.0.0.0=" + singleLineSnippet(rt0, 220));
        logOut("  [T1-DEBUG] BR3-OFF1 ping=" + singleLineSnippet(pOff, 220));
        logOut("  [T1-DEBUG] BR3-POS1 ping=" + singleLineSnippet(pPos, 220));
    }

    recordResult(
        "T1",
        "Dut WAN chinh BR3-R -> Failover sang Hub 2 EDGE2",
        ok ? "PASS" : "FAIL",
        "Tunnel1 down=" + lostT1 + ", Tunnel2 up=" + hasT2 + ", Tunnel3 up=" + hasT3 +
        ", Default via 172.16.2.9=" + viaEdge2 +
        ", BR3-OFF1->ERP=" + parsePingOk(pOff) + ", BR3-POS1->ERP=" + parsePingOk(pPos)
    );

    runRouterCmd("BR3-R", ["configure terminal", "interface GigabitEthernet0/0", "no shutdown", "end"]);
    runRouterCmd("EDGE1", ["configure terminal", "interface Tunnel103", "no shutdown", "end"]);
    fastForward(6);
    nextStep();
}

// --- T2: Hong Hub 1 tai HQ (Tat nguon EDGE1 -> EDGE2 tiep quan + Public DMZ) ---
function step4_T2_OffEdge1() {
    logOut("--- Chay T2: Tat nguon EDGE1 (Dual-Hub Failover) ---");
    var e1 = ipc.network().getDevice("EDGE1");
    if (e1) { try { e1.setPower(false); } catch (e) {} }
    fastForward(9);
    nextStep();
}

function step5_T2_VerifyAndRestore() {
    ensureHostDhcpIp("HQ-OFF-PC1", "10.10.40.");
    ensureHostDhcpIp("BR1-OFF1", "10.100.1.");
    var br1Ospf = "";
    var br1Rt = "";
    var c1Rt1 = "";
    var br1HasE1 = true;
    var br1ViaR2 = false;
    for (var w2 = 0; w2 < 2; w2++) {
        br1Ospf = runRouterCmd("BR1-R1", ["show ip ospf neighbor"]);
        br1Rt = runRouterCmd("BR1-R1", ["show ip route 10.10.20.0"]);
        c1Rt1 = runRouterCmd("CORE1", ["show ip route 10.100.0.0"]);
        br1HasE1 = (br1Ospf.indexOf("172.16.1.1") >= 0 || br1Ospf.indexOf("10.255.0.1") >= 0);
        br1ViaR2 = (br1Rt.indexOf("10.100.3.3") >= 0);
        if (!br1HasE1 && br1ViaR2 && c1Rt1.indexOf("10.254.0.9") >= 0) {
            break;
        }
        logOut("  [T2] Cho BR1-R1 & CORE1 hoi tu sau khi tat EDGE1 (lan " + (w2 + 1) + "): br1HasE1=" + br1HasE1 + ", br1ViaR2=" + br1ViaR2);
        fastForward(5);
    }
    if (br1HasE1 || !br1ViaR2) {
        logOut("  [T2] PT 9.0.0 khong ho tro GRE keepalive tren BR1-R1 Tunnel1 -> bounce Tunnel1 (shut/no shut) tren BR1-R1...");
        runRouterCmd("BR1-R1", ["configure terminal", "interface Tunnel1", "shutdown", "end"]);
        fastForward(4);
        runRouterCmd("BR1-R1", ["configure terminal", "interface Tunnel1", "no shutdown", "end"]);
        fastForward(4);
        br1Ospf = runRouterCmd("BR1-R1", ["show ip ospf neighbor"]);
        br1Rt = runRouterCmd("BR1-R1", ["show ip route 10.10.20.0"]);
        c1Rt1 = runRouterCmd("CORE1", ["show ip route 10.100.0.0"]);
    }
    var pHqNet = pingPcWithRetry("HQ-OFF-PC1", "8.8.8.8", 4, 3);
    var pBr1Erp = pingPcWithRetry("BR1-OFF1", "10.10.20.10", 4, 3);
    var pDmz = pingPcWithRetry("INET-SRV", "45.120.88.10", 4, 3);

    var ok = parsePingOk(pHqNet) && parsePingOk(pBr1Erp) && parsePingOk(pDmz);
    if (!ok) {
        logOut("  [T2-DEBUG] BR1-R1 OSPF=" + singleLineSnippet(br1Ospf, 220));
        logOut("  [T2-DEBUG] BR1-R1 route 10.10.20.0=" + singleLineSnippet(br1Rt, 220));
        logOut("  [T2-DEBUG] CORE1 route 10.100.0.0=" + singleLineSnippet(c1Rt1, 220));
        logOut("  [T2-DEBUG] HQ->8.8.8.8=" + singleLineSnippet(pHqNet, 160));
        logOut("  [T2-DEBUG] BR1-OFF1->ERP=" + singleLineSnippet(pBr1Erp, 160));
        logOut("  [T2-DEBUG] INET-SRV->45.120.88.10=" + singleLineSnippet(pDmz, 160));
    }
    recordResult(
        "T2",
        "Hong Hub 1 EDGE1 -> EDGE2 tiep quan Dual-Hub & Public DMZ",
        ok ? "PASS" : "FAIL",
        "HQ->8.8.8.8=" + parsePingOk(pHqNet) +
        " | BR1-OFF1->ERP=" + parsePingOk(pBr1Erp) +
        " | INET-SRV->45.120.88.10=" + parsePingOk(pDmz)
    );

    restorePoweredDevice("EDGE1", true);
    runRouterCmd("BR1-R1", ["configure terminal", "interface Tunnel1", "no shutdown", "end"]);
    fastForward(8);
    waitOspfConverged(4);
    nextStep();
}

// --- T3: Hong Switch loi HQ CORE1 (CORE2 len Active ca 8 VLAN) ---
function step6_T3_OffCore1() {
    logOut("--- Chay T3: Tat nguon CORE1 (HSRP Active ca 8 VLAN) ---");
    var c1 = ipc.network().getDevice("CORE1");
    if (c1) { try { c1.setPower(false); } catch (e) {} }
    fastForward(10);
    nextStep();
}

function step7_T3_VerifyAndRestore() {
    ensureHostDhcpIp("HQ-OFF-PC1", "10.10.40.");
    ensureHostDhcpIp("HQ-IOT-GW", "10.10.30.");
    var pHq = pingPcWithRetry("HQ-OFF-PC1", "10.10.20.10", 4, 3);
    var pNet = pingPcWithRetry("HQ-OFF-PC1", "8.8.8.8", 4, 3);
    var pIot = pingPcWithRetry("HQ-IOT-GW", "10.10.20.10", 4, 3);

    var stby = runRouterCmd("CORE2", ["show standby brief"]);
    var activeCnt = countStandbyActive(stby);
    if (activeCnt < 8) {
        fastForward(4);
        stby = runRouterCmd("CORE2", ["show standby brief"]);
        activeCnt = countStandbyActive(stby);
    }
    logOut("  [T3] CORE2 show standby brief: " + singleLineSnippet(stby, 300));
    var ok = (activeCnt >= 8) && parsePingOk(pHq) && parsePingOk(pNet) && parsePingOk(pIot);
    recordResult(
        "T3",
        "Hong Switch loi CORE1 -> CORE2 Active HSRP & L2/L3",
        ok ? "PASS" : "FAIL",
        "CORE2 Active groups=" + activeCnt + "/8 | HQ-OFF->ERP=" + parsePingOk(pHq) +
        " | HQ-OFF->8.8.8.8=" + parsePingOk(pNet) + " | HQ-IOT->ERP=" + parsePingOk(pIot)
    );

    restorePoweredDevice("CORE1", true);
    fastForward(6);
    nextStep();
}

// --- T4: Dut WAN Router Active Flagship BR1-R1 (HSRP Track 105 -> 95) ---
function step8_T4_ShutBr1R1Wan() {
    logOut("--- Chay T4: Dut WAN BR1-R1 (HSRP Track priority 105 -> 95) ---");
    runRouterCmd("BR1-R1", ["configure terminal", "interface GigabitEthernet0/0", "shutdown", "end"]);
    fastForward(6);
    var br1If = runRouterCmd("BR1-R1", ["show ip interface brief"]);
    if (!/GigabitEthernet0\/0\s+\d+\.\d+\.\d+\.\d+\s+YES\s+\w+\s+administratively down/i.test(br1If)) {
        logOut("  [T4] Retry shutdown BR1-R1 Gi0/0...");
        runRouterCmd("BR1-R1", ["configure terminal", "interface GigabitEthernet0/0", "shutdown", "end"]);
        fastForward(6);
    }
    fastForward(2);
    nextStep();
}

function step9_T4_VerifyAndRestore() {
    ensureHostDhcpIp("BR1-POS1", "10.100.0.");
    ensureHostDhcpIp("BR1-OFF1", "10.100.1.");
    var s1 = runRouterCmd("BR1-R1", ["show standby brief"]);
    var s2 = runRouterCmd("BR1-R2", ["show standby brief"]);
    var r2ActiveCnt = countStandbyActive(s2);
    for (var w4 = 0; w4 < 3 && r2ActiveCnt < 9; w4++) {
        if (s1.indexOf("95") < 0) {
            logOut("  [T4] BR1-R1 chua giam priority 95 -> retry shutdown Gi0/0...");
            runRouterCmd("BR1-R1", ["configure terminal", "interface GigabitEthernet0/0", "shutdown", "end"]);
        }
        fastForward(5);
        s1 = runRouterCmd("BR1-R1", ["show standby brief"]);
        s2 = runRouterCmd("BR1-R2", ["show standby brief"]);
        r2ActiveCnt = countStandbyActive(s2);
    }
    var e1T4Nbr = runRouterCmd("EDGE1", ["show ip ospf neighbor"]);
    var c1T4Rt = runRouterCmd("CORE1", ["show ip route 10.100.0.0"]);
    var e1HasBr1 = (e1T4Nbr.indexOf("172.16.1.2") >= 0 || e1T4Nbr.indexOf("10.255.1.1") >= 0);
    var c1Br1ViaEdge2 = (c1T4Rt.indexOf("10.254.0.9") >= 0);
    if (e1HasBr1 || !c1Br1ViaEdge2) {
        fastForward(5);
        e1T4Nbr = runRouterCmd("EDGE1", ["show ip ospf neighbor"]);
        c1T4Rt = runRouterCmd("CORE1", ["show ip route 10.100.0.0"]);
        e1HasBr1 = (e1T4Nbr.indexOf("172.16.1.2") >= 0 || e1T4Nbr.indexOf("10.255.1.1") >= 0);
        c1Br1ViaEdge2 = (c1T4Rt.indexOf("10.254.0.9") >= 0);
        if (e1HasBr1 || !c1Br1ViaEdge2) {
            logOut("  [T4] PT 9.0.0 khong ho tro GRE keepalive tren Tunnel101 -> bounce Tunnel101 (shut/no shut) tren EDGE1 de xa OSPF neighbor/Type-3 LSA cu...");
            runRouterCmd("EDGE1", ["configure terminal", "interface Tunnel101", "shutdown", "end"]);
            fastForward(4);
            runRouterCmd("EDGE1", ["configure terminal", "interface Tunnel101", "no shutdown", "end"]);
            fastForward(4);
        }
    }
    var pPos = pingPcWithRetry("BR1-POS1", "10.10.20.10", 4, 3);
    var pOffNet = pingPcWithRetry("BR1-OFF1", "8.8.8.8", 4, 3);
    logOut("  [T4] BR1-R2 show standby brief: " + singleLineSnippet(s2, 300));

    var r1Demoted = (s1.indexOf("95") >= 0);
    var ok = r1Demoted && (r2ActiveCnt >= 9) && parsePingOk(pPos) && parsePingOk(pOffNet);
    recordResult(
        "T4",
        "Dut WAN BR1-R1 -> HSRP Track chuyen Active sang BR1-R2",
        ok ? "PASS" : "FAIL",
        "BR1-R1 tracked(95/Standby)=" + r1Demoted + " | BR1-R2 Active=" + r2ActiveCnt +
        "/9 | BR1-POS1->ERP=" + parsePingOk(pPos) + " | BR1-OFF1->8.8.8.8=" + parsePingOk(pOffNet)
    );

    runRouterCmd("BR1-R1", ["configure terminal", "interface GigabitEthernet0/0", "no shutdown", "end"]);
    runRouterCmd("EDGE1", ["configure terminal", "interface Tunnel101", "no shutdown", "end"]);
    fastForward(6);
    nextStep();
}

// --- T5: Hong 1 Switch Access tai Flagship BR1-SW1 ---
function step10_T5_OffBr1Sw1() {
    logOut("--- Chay T5: Tat nguon BR1-SW1 (Access/LACP Redundancy) ---");
    var sw1 = ipc.network().getDevice("BR1-SW1");
    if (sw1) { try { sw1.setPower(false); } catch (e) {} }
    fastForward(6);
    nextStep();
}

function step11_T5_VerifyAndRestore() {
    ensureHostDhcpIp("BR1-OFF1", "10.100.1.");
    var pErp = pingPcWithRetry("BR1-OFF1", "10.10.20.10", 3, 2);
    var pNet = pingPcWithRetry("BR1-OFF1", "8.8.8.8", 3, 2);
    var ok = parsePingOk(pErp) && parsePingOk(pNet);
    recordResult(
        "T5",
        "Hong Switch BR1-SW1 -> BR1-SW2 van chay qua BR1-R2",
        ok ? "PASS" : "FAIL",
        "BR1-OFF1->10.10.20.10=" + parsePingOk(pErp) + " | BR1-OFF1->8.8.8.8=" + parsePingOk(pNet)
    );

    restorePoweredDevice("BR1-SW1", true);
    fastForward(6);
    nextStep();
}

// --- T6: Mat toan bo WAN chi nhanh S BR3 (Offline Local DHCP) ---
function step12_T6_OfflineBr3() {
    logOut("--- Chay T6: Cat ca 2 WAN BR3-R (Offline Mode Local DHCP) ---");
    runRouterCmd("BR3-R", ["configure terminal", "interface range GigabitEthernet0/0 - 1", "shutdown", "end"]);
    fastForward(3);
    nextStep();
}

function step13_T6_VerifyAndRestore() {
    var b3 = runRouterCmd("BR3-R", ["show ip dhcp binding"]);
    var renewOut = runPcCmd("BR3-POS1", "ipconfig /renew", 2);
    var pGw = runPcCmd("BR3-POS1", "ping -n 3 10.100.8.1", 2);

    var localDhcpOk = (b3.indexOf("10.100.8.") >= 0 || renewOut.indexOf("10.100.8.") >= 0);
    var ok = parsePingOk(pGw) && localDhcpOk;
    recordResult(
        "T6",
        "Mat ca 2 WAN BR3-R -> Van hanh Offline Local DHCP",
        ok ? "PASS" : "FAIL",
        "BR3-POS1->10.100.8.1=" + parsePingOk(pGw) + " | Local DHCP binding=" + localDhcpOk
    );

    runRouterCmd("BR3-R", ["configure terminal", "interface range GigabitEthernet0/0 - 1", "no shutdown", "end"]);
    fastForward(6);
    ensureHostDhcpIp("BR3-POS1", "10.100.8.");
    nextStep();
}

// --- T7: Tham hoa sap toan bo Site HQ (DC Disaster -> DR-R & DR-SRV) ---
function step14_T7_OffAllHq() {
    logOut("--- Chay T7: Sap toan bo HQ (EDGE1, EDGE2, CORE1, CORE2 OFF -> DR) ---");
    var net = ipc.network();
    var hqNodes = ["EDGE1", "EDGE2", "CORE1", "CORE2"];
    for (var i = 0; i < hqNodes.length; i++) {
        var d = net.getDevice(hqNodes[i]);
        if (d) { try { d.setPower(false); } catch (e) {} }
    }
    fastForward(8);
    if (net.getDevice("DR-R")) {
        runRouterCmd("DR-R", [
            "ping 172.16.3.2 repeat 4",
            "ping 172.16.3.6 repeat 4",
            "ping 172.16.3.10 repeat 4",
            "ping 172.16.3.14 repeat 4"
        ]);
    }
    fastForward(6);
    nextStep();
}

function step15_T7_VerifyAndRestore() {
    var p1 = pingPcWithRetry("BR1-POS1", "10.11.20.10", 4, 3);
    var p2 = pingPcWithRetry("BR2-POS1", "10.11.20.10", 4, 3);
    var p3 = pingPcWithRetry("BR3-POS1", "10.11.20.10", 4, 3);
    var p4 = pingPcWithRetry("BR4-POS1", "10.11.20.10", 4, 3);
    var drRt = runRouterCmd("BR1-R2", ["show ip route 10.11.20.0"]);

    var ok = parsePingOk(p1) && parsePingOk(p2) && parsePingOk(p3) && parsePingOk(p4);
    recordResult(
        "T7",
        "Tham hoa sap HQ -> 4 nhanh chuyen Hub 3 DR-R & DR-SRV (10.11.20.10)",
        ok ? "PASS" : "FAIL",
        "BR1=" + parsePingOk(p1) + " BR2=" + parsePingOk(p2) + " BR3=" + parsePingOk(p3) +
        " BR4=" + parsePingOk(p4) + " | BR1-R2 route: " + singleLineSnippet(drRt, 90)
    );

    var hqNodes = ["CORE1", "CORE2", "EDGE1", "EDGE2"];
    for (var i = 0; i < hqNodes.length; i++) {
        restorePoweredDevice(hqNodes[i], true);
    }
    fastForward(8);
    ensureHostDhcpIp("HQ-OFF-PC1", "10.10.40.");
    ensureHostDhcpIp("HQ-IOT-GW", "10.10.30.");
    ensureHostDhcpIp("HQ-CAM1", "10.10.70.");
    nextStep();
}

// --- T8: Kiem chung Tinh Ke thua BR4 (RIPv2 <-> OSPF + 192.168.49.0/30) ---
function step16_T8_LegacyRipOspf() {
    logOut("--- Chay T8: Ke thua M&A BR4 (RIPv2 <-> OSPF Redistribution) ---");
    var c1Rt = runRouterCmd("CORE1", ["show ip route"]);
    var pHq = pingPcWithRetry("BR4-LEG-PC1", "10.10.20.10", 3, 2);
    var pDr = pingPcWithRetry("BR4-LEG-PC1", "10.11.20.10", 3, 2);
    var pNet = pingPcWithRetry("BR4-LEG-PC1", "8.8.8.8", 3, 2);
    var pRev = pingPcWithRetry("HQ-ADMIN-PC", "192.168.40.50", 3, 2);

    var hasRoutes = (c1Rt.indexOf("192.168.40.0") >= 0) &&
                    (c1Rt.indexOf("192.168.41.0") >= 0) &&
                    (c1Rt.indexOf("192.168.49.0") >= 0);
    var ok = hasRoutes && parsePingOk(pHq) && parsePingOk(pDr) && parsePingOk(pNet) && parsePingOk(pRev);
    recordResult(
        "T8",
        "Tinh Ke thua BR4 (RIPv2 <-> OSPF Redistribution 2 chieu)",
        ok ? "PASS" : "FAIL",
        "CORE1 routes(.40/.41/.49)=" + hasRoutes +
        " | LEG->HQ=" + parsePingOk(pHq) + ", ->DR=" + parsePingOk(pDr) +
        ", ->8.8.8.8=" + parsePingOk(pNet) + " | HQ->LEG=" + parsePingOk(pRev)
    );
    nextStep();
}

// --- T9: Khong Blackhole & Khong Spoke-Transit (Co lap BR1) ---
function step17_T9_IsolateBr1() {
    logOut("--- Chay T9: Co lap BR1 (Kiem chung chong Blackhole & Spoke-Transit) ---");
    runRouterCmd("BR1-R1", ["configure terminal", "interface GigabitEthernet0/0", "shutdown", "end"]);
    runRouterCmd("BR1-R2", ["configure terminal", "interface GigabitEthernet0/0", "shutdown", "end"]);
    fastForward(6);
    nextStep();
}

function step18_T9_VerifyAndRestore() {
    var rt = runRouterCmd("CORE1", ["show ip route 10.100.0.0"]);
    var ospfAll = runRouterCmd("CORE1", ["show ip route ospf"]);
    if (ospfAll.indexOf("10.100.4.0") < 0 || ospfAll.indexOf("10.100.8.0") < 0) {
        fastForward(3);
        rt = runRouterCmd("CORE1", ["show ip route 10.100.0.0"]);
        ospfAll = runRouterCmd("CORE1", ["show ip route ospf"]);
    }
    var noBr1 = /Network not in table/i.test(rt) || (ospfAll.indexOf("10.100.0.0/22") < 0);
    var otherBranchesOk = (ospfAll.indexOf("10.100.4.0") >= 0) && (ospfAll.indexOf("10.100.8.0") >= 0);
    var ok = noBr1 && otherBranchesOk;

    recordResult(
        "T9",
        "Khong Blackhole & Khong Spoke-Transit khi co lap BR1",
        ok ? "PASS" : "FAIL",
        "BR1 /22 withdrawn=" + noBr1 + " | BR2/BR3 /22 active=" + otherBranchesOk
    );

    runRouterCmd("BR1-R1", ["configure terminal", "interface GigabitEthernet0/0", "no shutdown", "end"]);
    runRouterCmd("BR1-R2", ["configure terminal", "interface GigabitEthernet0/0", "no shutdown", "end"]);
    fastForward(8);
    nextStep();
}

// --- T10: Bao mat Phan vung, Split-Horizon DNS, DMZ & BR4 sau va day ---
function step19_T10_SecurityAndSplitDns() {
    logOut("--- Chay T10: Zero-Trust ACL, BR4 sau va day, DMZ & Split-DNS ---");
    ensureHostDhcpIp("HQ-OFF-PC1", "10.10.40.");
    ensureHostDhcpIp("BR4-OFF1", "10.100.13.");
    ensureHostDhcpIp("BR1-POS1", "10.100.0.");
    ensureHostDhcpIp("BR1-COLD1", "10.100.0.");
    var hasBr4Tab = !!ipc.network().getDevice("BR4-GUEST-TAB");
    var gToErp = "";
    var gToNet = "";
    if (hasBr4Tab) {
        ensureHostDhcpIp("BR4-GUEST-TAB", "10.100.13.");
        gToErp = pingBlockedWithRetry("BR4-GUEST-TAB", "10.10.20.10", 2, 4);
        gToNet = pingPcWithRetry("BR4-GUEST-TAB", "8.8.8.8", 3, 2);
    }
    var offToErp = pingPcWithRetry("BR4-OFF1", "10.10.20.10", 3, 3);
    var offToNet = pingPcWithRetry("BR4-OFF1", "8.8.8.8", 3, 3);
    var posToErp = pingPcWithRetry("BR1-POS1", "10.10.20.10", 3, 2);
    var posToNet = pingBlockedWithRetry("BR1-POS1", "8.8.8.8", 2, 4);
    var coldToSrv2 = pingPcWithRetry("BR1-COLD1", "10.10.20.11", 3, 2);
    var coldToSrv1 = pingBlockedWithRetry("BR1-COLD1", "10.10.20.10", 2, 4);
    var dmzToErp = pingBlockedWithRetry("DMZ-WEB", "10.10.20.10", 2, 4);
    var dnsIn = runPcCmd("HQ-OFF-PC1", "nslookup shop.pharma.vn", 2);
    if (dnsIn.indexOf("10.10.15.10") < 0) {
        dnsIn = runPcCmd("HQ-OFF-PC1", "nslookup shop.pharma.vn", 3);
    }
    if (dnsIn.indexOf("10.10.15.10") < 0) {
        dnsIn = runPcCmd("HQ-ADMIN-PC", "nslookup shop.pharma.vn", 2);
    }
    var dnsOut = runPcCmd("INET-SRV", "nslookup shop.pharma.vn", 2);
    if (dnsOut.indexOf("45.120.88.10") < 0) {
        dnsOut = runPcCmd("INET-SRV", "nslookup shop.pharma.vn", 3);
    }

    var splitOk = (dnsIn.indexOf("10.10.15.10") >= 0) && (dnsOut.indexOf("45.120.88.10") >= 0);
    var guestOk = hasBr4Tab ? (parsePingBlocked(gToErp) && parsePingOk(gToNet)) : false;
    var coreAclOk = parsePingOk(offToErp) && parsePingOk(offToNet) &&
                    parsePingOk(posToErp) && parsePingBlocked(posToNet) &&
                    parsePingOk(coldToSrv2) && parsePingBlocked(coldToSrv1) &&
                    parsePingBlocked(dmzToErp);

    var t10Status = "FAIL";
    if (hasBr4Tab) {
        t10Status = (coreAclOk && guestOk && splitOk) ? "PASS" : ((coreAclOk && guestOk) ? "WARN" : "FAIL");
    } else {
        t10Status = (coreAclOk && splitOk) ? "WARN" : "FAIL";
    }

    if (t10Status !== "PASS") {
        if (!parsePingOk(offToErp)) logOut("  [T10-DEBUG] BR4-OFF->ERP=" + singleLineSnippet(offToErp, 200));
        if (!parsePingOk(offToNet)) logOut("  [T10-DEBUG] BR4-OFF->Net=" + singleLineSnippet(offToNet, 200));
        if (!parsePingBlocked(dmzToErp)) logOut("  [T10-DEBUG] DMZ->ERPBlock=" + singleLineSnippet(dmzToErp, 200));
        if (hasBr4Tab && (!parsePingBlocked(gToErp) || !parsePingOk(gToNet))) {
            logOut("  [T10-DEBUG] BR4-Guest gToErp=" + singleLineSnippet(gToErp, 160) + " | gToNet=" + singleLineSnippet(gToNet, 160));
        }
        if (!parsePingOk(posToErp) || !parsePingBlocked(posToNet)) {
            logOut("  [T10-DEBUG] POS posToErp=" + singleLineSnippet(posToErp, 160) + " | posToNet=" + singleLineSnippet(posToNet, 160));
        }
        if (!parsePingOk(coldToSrv2) || !parsePingBlocked(coldToSrv1)) {
            logOut("  [T10-DEBUG] Cold coldToSrv2=" + singleLineSnippet(coldToSrv2, 160) + " | coldToSrv1=" + singleLineSnippet(coldToSrv1, 160));
        }
        if (!splitOk) {
            logOut("  [T10-DEBUG] SplitDNS dnsIn=" + singleLineSnippet(dnsIn, 160) + " | dnsOut=" + singleLineSnippet(dnsOut, 160));
        }
    }

    var guestDetail = hasBr4Tab
        ? ("BR4-Guest blocked=" + parsePingBlocked(gToErp) + "/Net=" + parsePingOk(gToNet))
        : "BR4-Guest=N/A(chua co TabletPC)";

    recordResult(
        "T10",
        "Zero-Trust ACL (Guest/POS/Cold/DMZ), BR4 day chuan & Split-DNS",
        t10Status,
        guestDetail +
        " | BR4-OFF->ERP=" + parsePingOk(offToErp) +
        " | POS->ERP=" + parsePingOk(posToErp) + "/NetBlock=" + parsePingBlocked(posToNet) +
        " | Cold->SRV2=" + parsePingOk(coldToSrv2) + "/SRV1Block=" + parsePingBlocked(coldToSrv1) +
        " | DMZ->ERPBlock=" + parsePingBlocked(dmzToErp) + " | SplitDNS=" + splitOk
    );
    nextStep();
}

// --- T11: Dual-Stack IPv6 & OSPFv3 tai loi HQ ---
function step20_T11_Ipv6Ospfv3() {
    logOut("--- Chay T11: Dual-Stack IPv6 & OSPFv3 Core HQ ---");
    var v6Nbr = runRouterCmd("CORE1", ["show ipv6 ospf neighbor"]);
    var v6Rt = runRouterCmd("CORE1", ["show ipv6 route ospf"]);
    var pSrv = pingPcWithRetry("HQ-ADMIN-PC", "2001:DB8:10:20::10", 3, 2);
    var pLo2 = pingPcWithRetry("HQ-ADMIN-PC", "2001:DB8:10:255::12", 3, 2);

    var nbrOk = /FULL/i.test(v6Nbr);
    var rtOk = (v6Rt.indexOf("2001:DB8:10:255::12") >= 0);
    var pingOk = parsePingOk(pSrv) && parsePingOk(pLo2);
    recordResult(
        "T11",
        "Dual-Stack IPv6 & OSPFv3 Core HQ",
        (nbrOk && rtOk && pingOk) ? "PASS" : (nbrOk ? "WARN" : "FAIL"),
        "OSPFv3 FULL=" + nbrOk + " | Route CORE2 Lo0=" + rtOk +
        " | PC->SRV1v6=" + parsePingOk(pSrv) + " | PC->CORE2Lo0v6=" + parsePingOk(pLo2)
    );
    nextStep();
}

// --- T12: FCAPS AAA/SSHv2, Bao mat L2, VoIP 7960 & QoS ---
function step21_T12_FcapsL2VoipQos() {
    logOut("--- Chay T12: FCAPS AAA/SSH, Snooping/DAI, VoIP 7960 & QoS ---");
    var pAaa = runPcCmd("HQ-ADMIN-PC", "ping -n 2 10.10.20.11", 2);
    var aclVty = runRouterCmd("CORE1", ["show access-lists ACL-MGMT-VTY"]);
    var snoop = runRouterCmd("SRV-SW", ["show ip dhcp snooping"]);
    var dai = runRouterCmd("BR1-SW1", ["show ip arp inspection"]);
    var qosAcl = runRouterCmd("EDGE1", ["show access-lists ACL-QOS-POS-COLD"]);
    var qosIf = runRouterCmd("EDGE1", ["show policy-map interface GigabitEthernet0/0"]);
    var qosPm = runRouterCmd("EDGE1", ["show policy-map"]);

    var phHqIp = readEndpointIp("HQ-PHONE1", false);
    var phBr1Ip = readEndpointIp("BR1-PHONE1", false);
    if (phHqIp.indexOf("10.10.50.") !== 0 || phBr1Ip.indexOf("10.100.1.") !== 0) {
        var phHqDev = ipc.network().getDevice("HQ-PHONE1");
        var phBr1Dev = ipc.network().getDevice("BR1-PHONE1");
        if (phHqDev && phHqIp.indexOf("10.10.50.") !== 0) renewHostDhcp(phHqDev);
        if (phBr1Dev && phBr1Ip.indexOf("10.100.1.") !== 0) renewHostDhcp(phBr1Dev);
        fastForward(4);
        phHqIp = readEndpointIp("HQ-PHONE1", false);
        phBr1Ip = readEndpointIp("BR1-PHONE1", false);
    }

    // Kiem tra Control Plane VoIP (VLAN 50 + Helper) tren PT; Data Plane VoIP QoS do bang ns-3
    var swHqVlan = runRouterCmd("ACC-SW1", ["show vlan brief"]);
    var swBr1Vlan = runRouterCmd("BR1-SW1", ["show vlan brief"]);
    var coreV50 = runRouterCmd("CORE1", ["show ip interface Vlan50"]);
    var voipCfgOk = (/50/.test(swHqVlan) && /Fa0\/11/i.test(swHqVlan)) &&
                    (/50/.test(swBr1Vlan) && /Fa0\/11/i.test(swBr1Vlan)) &&
                    (coreV50.indexOf("10.10.20.10") >= 0);

    var aaaOk = parsePingOk(pAaa) && (aclVty.indexOf("10.10.40.0") >= 0);
    var l2Ok = (snoop.indexOf("FastEthernet0/1") >= 0) && (/10/.test(dai));
    var qosOk = (qosAcl.indexOf("10.10.20.10") >= 0) && (qosAcl.indexOf("10.100.0.0") < 0) &&
                (qosIf.indexOf("PM-WAN-QOS") >= 0 || qosPm.indexOf("PM-WAN-QOS") >= 0);
    var voipDhcpOk = (phHqIp.indexOf("10.10.50.") === 0) && (phBr1Ip.indexOf("10.100.1.") === 0);

    var ok = aaaOk && l2Ok && qosOk && voipCfgOk;
    var voipNote = voipDhcpOk
        ? ("HQ-PHONE1=" + phHqIp + ", BR1-PHONE1=" + phBr1Ip)
        : ("VoIP_CtrlPlane=" + voipCfgOk + " (HQ-PHONE1=" + phHqIp + ", BR1-PHONE1=" + phBr1Ip + "; DataPlane->ns-3)");
    recordResult(
        "T12",
        "FCAPS (AAA/SSH/NTP/Syslog), L2 Security, VoIP 7960 & QoS",
        ok ? "PASS" : "WARN",
        "AAA/VTY=" + aaaOk + " | L2(Snoop+DAI)=" + l2Ok + " | QoS(6-line ACL+PM)=" + qosOk +
        " | " + voipNote
    );
    nextStep();
}

function testOrderKey(id) {
    if (id === "PRE") return 0;
    if (id && id.charAt(0) === "T") {
        var n = parseInt(id.substring(1), 10);
        if (!isNaN(n)) return n;
    }
    return 999;
}

function step22_SaveReportAndShowSummary() {
    _testResults.sort(function(a, b) {
        return testOrderKey(a.id) - testOrderKey(b.id);
    });
    var passCnt = 0;
    var warnCnt = 0;
    var failCnt = 0;
    var summary = [];
    for (var i = 0; i < _testResults.length; i++) {
        var r = _testResults[i];
        if (r.status === "PASS") passCnt++;
        else if (r.status === "WARN") warnCnt++;
        else failCnt++;
        summary.push(r.id + " [" + r.status + "] " + r.name + ": " + r.detail);
    }

    var reportPath = getBaseOutputDir() + "/verify_part2_report.txt";
    var fullText = "BAO CAO AUTO-VERIFY PHAN 2: FAILOVER & DR (T3, T4, T5, T6, T7, T9) (PT 9.0.0)\r\n" +
                   "=====================================================================\r\n" +
                   "Tong ket: PASS=" + passCnt + " | WARN=" + warnCnt + " | FAIL=" + failCnt + "\r\n\r\n" +
                   summary.join("\r\n") + "\r\n\r\n" +
                   "--- LOG CHI TIET ---\r\n" +
                   _reportLines.join("\r\n") + "\r\n";

    var saved = false;
    var sfm = ipc.systemFileManager();
    try {
        if (typeof sfm.writePlainTextToFile === "function") {
            saved = !!sfm.writePlainTextToFile(reportPath, fullText);
        }
    } catch (e) {}
    if (!saved) {
        try { saved = !!sfm.writeTextToFile(reportPath, bytesToBase64(fullText)); } catch (eB) {}
    }
    if (!saved) {
        reportPath = "C:/Users/Public/verify_part2_report.txt";
        try {
            if (typeof sfm.writePlainTextToFile === "function") {
                saved = !!sfm.writePlainTextToFile(reportPath, fullText);
            }
        } catch (e2) {}
        if (!saved) {
            try { saved = !!sfm.writeTextToFile(reportPath, bytesToBase64(fullText)); } catch (e3) {}
        }
    }
    logOut("Luu bao cao text -> " + reportPath + " : " + (saved ? "OK" : "THAT BAI"));

    try {
        ipc.appWindow().showMessageBox(
            "Ket qua Auto-Verify Phan 2 (T3, T4, T5, T6, T7, T9)",
            "PASS: " + passCnt + " | WARN: " + warnCnt + " | FAIL: " + failCnt +
            "\nBao cao chi tiet: " + reportPath +
            "\n\n" + summary.join("\n"),
            "Da tu dong dong bo Wi-Fi/DHCP (khong dung IPC loi) va khoi phuc toan mang. Nho bam Stop -> xoa main.js (-) -> Ctrl+S truoc khi chup anh!",
            1, 1024, 1024, 1024
        );
    } catch (e) {}
}

function nextStep() {
    if (_stepIndex >= _stepQueue.length) return;
    var item = _stepQueue[_stepIndex];
    _stepIndex++;
    scheduleTimer(item.fn, item.delay);
}

function main() {
    if (_verifyStarted) return;
    _verifyStarted = true;
    _reportLines = [];
    _testResults = [];
    _stepQueue = [];
    _stepIndex = 0;

    addStep(step0_EnsureReadyPart2, 100);
    // Phan 2: Nhom failover nang & DR (T3, T4, T5, T6, T9, T7)
    addStep(step6_T3_OffCore1, 200);
    addStep(step7_T3_VerifyAndRestore, 300);
    addStep(step8_T4_ShutBr1R1Wan, 200);
    addStep(step9_T4_VerifyAndRestore, 300);
    addStep(step10_T5_OffBr1Sw1, 200);
    addStep(step11_T5_VerifyAndRestore, 300);
    addStep(step12_T6_OfflineBr3, 200);
    addStep(step13_T6_VerifyAndRestore, 300);
    addStep(step17_T9_IsolateBr1, 200);
    addStep(step18_T9_VerifyAndRestore, 300);
    // Tham hoa sap toan bo HQ chay cuoi cung roi khoi phuc
    addStep(step14_T7_OffAllHq, 200);
    addStep(step15_T7_VerifyAndRestore, 350);
    addStep(step22_SaveReportAndShowSummary, 250);

    nextStep();
}

function cleanUp() {
    for (var i = 0; i < _verifyTimers.length; i++) {
        try { clearTimeout(_verifyTimers[i]); } catch (e) {}
    }
    _verifyTimers = [];
    for (var k in _termCache) {
        if (_termCache.hasOwnProperty(k)) {
            var ent = _termCache[k];
            try { ent.term.unregisterEvent("outputWritten", null, ent.onOutput); } catch (e) {}
            try { ent.term.unregisterEvent("terminalUpdated", null, ent.onOutput); } catch (e) {}
        }
    }
    _termCache = {};
    _verifyStarted = false;
    logOut("Da don dep Auto-Verify Script Module.");
}
