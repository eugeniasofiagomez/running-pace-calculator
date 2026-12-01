
const KM_PER_MILE = 1.609344;

const form = document.getElementById("paceForm");
const results = document.getElementById("results");
const error = document.getElementById("error");

// Convert seconds into minutes and seconds.
function formatPace(totalSeconds) {
    const rounded = Math.round(totalSeconds);
    const minutes = Math.floor(rounded / 60);
    const seconds = rounded % 60;

    return `${minutes}:${String(seconds).padStart(2, "0")}`;
}

// Convert seconds into hours, minutes, and seconds.
function formatTime(totalSeconds) {
    const rounded = Math.round(totalSeconds);

    const hours = Math.floor(rounded / 3600);
    const minutes = Math.floor((rounded % 3600) / 60);
    const seconds = rounded % 60;

    return `${hours}:${String(minutes).padStart(2, "0")}:${String(seconds).padStart(2, "0")}`;
}

// Calculate results when the user submits the form.
form.addEventListener("submit", function (event) {

    event.preventDefault();

    const distance = Number(
        document.getElementById("distance").value
    );

    const unit = document.getElementById("unit").value;

    const hours = Number(
        document.getElementById("hours").value
    );

    const minutes = Number(
        document.getElementById("minutes").value
    );

    const seconds = Number(
        document.getElementById("seconds").value
    );

    const totalSeconds =
        (hours * 3600) + (minutes * 60) + seconds;

    // Validate user input.
    if (!Number.isFinite(distance) ||
        distance <= 0 ||
        !Number.isFinite(totalSeconds) ||
        totalSeconds <= 0 ||
        ![hours, minutes, seconds].every(Number.isInteger) ||
        hours < 0 ||
        minutes < 0 || minutes >= 60 ||
        seconds < 0 || seconds >= 60) {

        error.textContent =
            "Please enter a valid distance and time.";

        results.hidden = true;
        return;
    }

    error.textContent = "";

    // Convert distance to kilometers and miles.
    const distanceKm =
        unit === "mi" ? distance * KM_PER_MILE : distance;

    const distanceMiles = distanceKm / KM_PER_MILE;

    // Calculate average pace.
    const paceKm = totalSeconds / distanceKm;
    const paceMile = totalSeconds / distanceMiles;

    // Calculate average speed.
    const totalHours = totalSeconds / 3600;

    const speedKm = distanceKm / totalHours;
    const speedMile = distanceMiles / totalHours;

    // Display pace and speed.
    document.getElementById("paceKm").textContent =
        formatPace(paceKm);

    document.getElementById("paceMile").textContent =
        formatPace(paceMile);

    document.getElementById("speedKm").textContent =
        speedKm.toFixed(2);

    document.getElementById("speedMile").textContent =
        speedMile.toFixed(2);

    // Calculate projected race finish times.
    document.getElementById("race5k").textContent =
        formatTime(paceKm * 5);

    document.getElementById("race10k").textContent =
        formatTime(paceKm * 10);

    document.getElementById("raceHalf").textContent =
        formatTime(paceKm * 21.0975);

    document.getElementById("raceFull").textContent =
        formatTime(paceKm * 42.195);

    results.hidden = false;

    results.scrollIntoView({
        behavior: "smooth",
        block: "nearest"
    });
});
