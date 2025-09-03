fetch("../data.json")
    .then(r => r.json())
    .then(d => {
        fillInvite(d);
        startCountdown(d);
    })
    .catch(err => console.error(err));

function fillInvite(data) {
    document.getElementById("names").textContent = `${data.bride} & ${data.groom}`;
    document.getElementById("date").textContent = data.date;

    document.getElementById("ceremony-location").textContent = data.ceremonyLocation;
    document.getElementById("ceremony-time").textContent = data.ceremonyTime;
    document.getElementById("banquet-location").textContent = data.banquetLocation;
    document.getElementById("banquet-time").textContent = data.banquetTime;

    document.getElementById("couple-img").src = "../" + data.image;
}

// Анімація "появи" при скролі
const observer = new IntersectionObserver(entries => {
    entries.forEach(e => {
        if (e.isIntersecting) e.target.classList.add("visible");
    });
}, { threshold: 0.15 });

document.querySelectorAll(".title, h3, p, .cursive, img, .time, .line, .event, .desc, .countdown")
    .forEach(el => observer.observe(el));

// Лічильник
function startCountdown(data) {
    const [day, month, year] = data.date.split(".");
    const [hours, minutes] = (data.ceremonyTime || "00:00").split(":");

    const targetDate = new Date(year, month - 1, day, hours, minutes);

    function updateCountdown() {
        const now = new Date();
        const diff = targetDate - now;

        if (diff <= 0) {
            document.getElementById("countdown").textContent = "Вже настав наш особливий день!";
            return;
        }

        const days = Math.floor(diff / (1000 * 60 * 60 * 24));
        const hours = Math.floor((diff / (1000 * 60 * 60)) % 24);
        const minutes = Math.floor((diff / (1000 * 60)) % 60);
        const seconds = Math.floor((diff / 1000) % 60);

        document.getElementById("countdown").innerHTML = `
        <div class="countdown-item">
            ${days.toString().padStart(2, "0")}<br><span>днів</span>
        </div>
        <div class="countdown-item">
            ${hours.toString().padStart(2, "0")}<br><span>годин</span>
        </div>
        <div class="countdown-item">
            ${minutes.toString().padStart(2, "0")}<br><span>хвилин</span>
        </div>
        <div class="countdown-item">
            ${seconds.toString().padStart(2, "0")}<br><span>секунд</span>
        </div>`;

    }

    updateCountdown(); // Перший виклик
    setInterval(updateCountdown, 1000); // Оновлення щосекунди
}
