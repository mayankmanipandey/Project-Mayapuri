/**
 * Project Mayapuri - Audio & Dialogue Engine Simulator
 * Simulates contextual voiceover routing, police wireless DSP chatter,
 * and procedural satirical in-car radio commercials.
 */

const DIALOGUE_DATABASE = {
    VICKY_STUNT: [
        { vo: "Dharavi ka Formula 1 hai yeh, sambhal ke baith!", lang: "Hindi", sub: "This is Dharavi's Formula 1, hold on tight!" },
        { vo: "Arey meter chal raha hai aur dil ki dhadkan bhi!", lang: "Hindi", sub: "The meter is ticking and so is the heart rate!" }
    ],
    VICKY_GUN_JAM: [
        { vo: "Saala chor bazaar ka maal... aisi time pe dhoka deta hai!", lang: "Hindi", sub: "Damn black market scrap... always jams at the worst time!" }
    ],
    PEDESTRIAN_NEAR_MISS: [
        { vo: "Ae andha hai kya re?! Ghar pe maa-baap nahi hain tere?!", lang: "Bambaiya Hindi", sub: "Hey are you blind?! Don't you have parents at home?!" },
        { vo: "Arre baghoon chal na re bhadya! Jiv dyaycha aahe ka?!", lang: "Marathi", sub: "Watch where you are driving idiot! Do you want to die?!" }
    ],
    POLICE_DISPATCH_ALERT: [
        { vo: "[SQUELCH] Control Room to PCR 4: Suspect in black Scorpio spotted crossing Sea Link at 130 km/h! Lay spikes at Bandra Naka! [OVER]", lang: "Hinglish/Police", bandpass: "300Hz-3kHz" },
        { vo: "[SQUELCH] Sarva Beat Constables dhyan dya: Dharavi gully madhe firing cha aawaz aala ahe. Code Red! [OVER]", lang: "Marathi/Police", bandpass: "300Hz-3kHz" }
    ],
    RADIO_COMMERCIALS: [
        { station: "98.3 Mayapuri Mirchi", ad: "Ghar ek baar banta hai! Lagaiye Shree Balaji TMT Sariya! Bhukamp aaye ya CID ki raid, deewar kabhi nahi tutegi!" },
        { station: "Pradesh News 24", ad: "Mayapuri ke dil mein paaiye apna sapno ka 1-BHK! Sea-view breeze aur station se sirf do minute... Call 9988-BABU!" }
    ]
};

function playAudioEvent(eventCategory) {
    const list = DIALOGUE_DATABASE[eventCategory];
    if (!list || list.length === 0) return;

    const item = list[Math.floor(Math.random() * list.length)];
    const timestamp = new Date().toLocaleTimeString();

    console.log(`\n[${timestamp}] >>> AUDIO TRIGGER: <${eventCategory}>`);
    if (item.bandpass) {
        console.log(`  [DSP FILTER]: Bandpass Active (${item.bandpass}) + Radio Squelch Distortion`);
    }
    console.log(`  [VOICE AUDIO]: "${item.vo || item.ad}"`);
    if (item.sub) {
        console.log(`  [SUBTITLE]   : "${item.sub}" [Dialect: ${item.lang}]`);
    }
    if (item.station) {
        console.log(`  [BROADCAST]  : Station [${item.station}]`);
    }
}

function runAudioSimulationSuite() {
    console.log("===============================================================================");
    console.log("       PROJECT MAYAPURI: METASOUNDS & DIALOGUE DISPATCH SIMULATOR              ");
    console.log("===============================================================================");

    playAudioEvent("VICKY_STUNT");
    playAudioEvent("PEDESTRIAN_NEAR_MISS");
    playAudioEvent("VICKY_GUN_JAM");
    playAudioEvent("POLICE_DISPATCH_ALERT");
    playAudioEvent("RADIO_COMMERCIALS");
}

runAudioSimulationSuite();
