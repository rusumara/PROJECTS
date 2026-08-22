//==============================================================
// EMBERS
//==============================================================

(function spawnEmbers() {

    const field = document.getElementById("embers");

    if (!field) return;

    for (let i = 0; i < 28; i++) {

        const dot = document.createElement("div");

        dot.className = "ember-dot";

        dot.style.left = Math.random() * 100 + "vw";
        dot.style.animationDuration = (6 + Math.random() * 8) + "s";
        dot.style.animationDelay = Math.random() * 8 + "s";

        field.appendChild(dot);

    }

})();


//==============================================================
// BATTLE
//==============================================================

(function () {

    if (!window.battleData) return;

    const battle = window.battleData;

    const heroCard = document.getElementById("heroCard");
    const monsterCard = document.getElementById("monsterCard");

    if (!heroCard || !monsterCard) return;

    const heroFill = document.getElementById("heroFill");
    const monsterFill = document.getElementById("monsterFill");

    const heroHPText = document.getElementById("heroHPText");
    const monsterHPText = document.getElementById("monsterHPText");

    const roundBadge = document.getElementById("roundBadge");

    const logPanel = document.getElementById("logPanel");

    const skillBanner = document.getElementById("skillBanner");

    const winnerOverlay = document.getElementById("winnerOverlay");
    const winnerName = document.getElementById("winnerName");


//==============================================================
// HP
//==============================================================

    const heroMaxHP = battle.heroStats.health;
    const monsterMaxHP = battle.monsterStats.health;

    let heroHP = heroMaxHP;
    let monsterHP = monsterMaxHP;


//==============================================================
// WAIT
//==============================================================

    function wait(ms) {

        return new Promise(resolve => setTimeout(resolve, ms));

    }


//==============================================================
// UPDATE HP
//==============================================================

    function updateHP(side) {

        const hp = side === "hero" ? heroHP : monsterHP;

        const max = side === "hero"
            ? heroMaxHP
            : monsterMaxHP;

        const fill = side === "hero"
            ? heroFill
            : monsterFill;

        const text = side === "hero"
            ? heroHPText
            : monsterHPText;

        const percent = Math.max(0, hp / max * 100);

        fill.style.width = percent + "%";

        if (percent > 60)
            fill.style.background = "#42d95b";

        else if (percent > 30)
            fill.style.background = "#f0b93d";

        else
            fill.style.background = "#d94848";

        text.textContent = hp + " / " + max;

        fill.classList.remove("hp-low");

        if (percent <= 25 && hp > 0)
            fill.classList.add("hp-low");

    }

    updateHP("hero");
    updateHP("monster");


//==============================================================
// LOG
//==============================================================

    function addLog(text, round = false) {

        const p = document.createElement("p");

        p.textContent = text;

        if (round)
            p.style.color = "#d9b24a";

        logPanel.appendChild(p);

        logPanel.scrollTop = logPanel.scrollHeight;

    }


//==============================================================
// SKILL BANNER
//==============================================================

    function showSkill(name) {

        skillBanner.textContent = name;

        skillBanner.classList.add("show");

        setTimeout(() => {

            skillBanner.classList.remove("show");

        }, 1000);

    }


//==============================================================
// DAMAGE POPUP
//==============================================================

    function showDamage(card, text, type = "normal") {

        const dmg = document.createElement("div");

        dmg.className = "damage";

        if (type === "miss")
            dmg.classList.add("miss");

        if (type === "critical")
            dmg.classList.add("critical");

        if (type === "heal")
            dmg.classList.add("heal");

        dmg.textContent = text;

        card.appendChild(dmg);

        setTimeout(() => {

            dmg.remove();

        }, 900);

    }


//==============================================================
// BUILD TURNS
//==============================================================

    function buildTurns() {

        if (battle.turns)
            return battle.turns;

        return [];

    }

    const turns = buildTurns();

    let currentTurn = 0;

//==============================================================
// ANIMATIONS
//==============================================================

function attackAnimation(attackerCard) {

    attackerCard.classList.add("attack");

    setTimeout(() => {

        attackerCard.classList.remove("attack");

    }, 450);

}

function hitAnimation(defenderCard) {

    defenderCard.classList.add("hit");
    defenderCard.classList.add("shake");

    setTimeout(() => {

        defenderCard.classList.remove("hit");
        defenderCard.classList.remove("shake");

    }, 400);

}


//==============================================================
// PLAY ONE TURN
//==============================================================

async function playTurn(turn) {

    //----------------------------------------------------------
    // ROUND
    //----------------------------------------------------------

    if (turn.type === "round") {

        roundBadge.textContent = "⚔ ROUND " + turn.round + " ⚔";

        addLog(turn.text, true);

        await wait(700);

        return;

    }

    //----------------------------------------------------------
    // HERO / MONSTER
    //----------------------------------------------------------

    const attackerCard =
        turn.attacker === "hero"
            ? heroCard
            : monsterCard;

    const defenderCard =
        turn.defender === "hero"
            ? heroCard
            : monsterCard;


    //----------------------------------------------------------
    // ATTACK
    //----------------------------------------------------------

    attackAnimation(attackerCard);

    await wait(250);


    //----------------------------------------------------------
    // SKILL
    //----------------------------------------------------------

    if (turn.skill) {

        showSkill(turn.skill);

    }


    //----------------------------------------------------------
    // MISS
    //----------------------------------------------------------

    if (turn.miss) {

        hitAnimation(defenderCard);

        showDamage(
            defenderCard,
            "MISS",
            "miss"
        );

        addLog(turn.text);

        await wait(850);

        return;

    }


    //----------------------------------------------------------
    // DAMAGE
    //----------------------------------------------------------

    hitAnimation(defenderCard);


    if (turn.damage !== undefined &&
        turn.damage !== null) {

        showDamage(

            defenderCard,

            "-" + turn.damage

        );

    }


    //----------------------------------------------------------
    // UPDATE HP
    //----------------------------------------------------------

    if (turn.healthAfter !== undefined &&
        turn.healthAfter !== null) {

        if (turn.defender === "hero") {

            heroHP = turn.healthAfter;

            updateHP("hero");

        }

        else {

            monsterHP = turn.healthAfter;

            updateHP("monster");

        }

    }

    else if (turn.damage !== undefined &&
        turn.damage !== null) {

        if (turn.defender === "hero") {

            heroHP = Math.max(

                0,

                heroHP - turn.damage

            );

            updateHP("hero");

        }

        else {

            monsterHP = Math.max(

                0,

                monsterHP - turn.damage

            );

            updateHP("monster");

        }

    }


    //----------------------------------------------------------
    // CRITICAL DAMAGE
    //----------------------------------------------------------

    if (turn.damage >= 25) {

        showDamage(

            defenderCard,

            "CRITICAL!",

            "critical"

        );

    }


    //----------------------------------------------------------
    // LOG
    //----------------------------------------------------------

    addLog(turn.text);


    //----------------------------------------------------------
    // WAIT
    //----------------------------------------------------------

    await wait(900);

}

//==============================================================
// PLAY ENTIRE BATTLE
//==============================================================

async function playBattle() {

    for (const turn of turns) {

        await playTurn(turn);

    }

    await wait(700);

    showWinner();

}


//==============================================================
// WINNER
//==============================================================

function showWinner() {

    let text = "";

    switch (battle.winner) {

        case "Hero":

            text = "KRATOS";

            break;

        case "Monster":

            text = "MONSTER";

            break;

        default:

            text = "DRAW";

            break;

    }

    winnerName.textContent = text;

    winnerOverlay.classList.add("show");

}


//==============================================================
// OPTIONAL CLICK TO CLOSE
//==============================================================

winnerOverlay.addEventListener("click", function(e){

    if(e.target === winnerOverlay){

        winnerOverlay.classList.remove("show");

    }

});


//==============================================================
// START
//==============================================================

playBattle();

})();
