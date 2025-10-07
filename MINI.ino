#include <WiFi.h>
#include <DHT.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>

#define DHTPIN 15
#define DHTTYPE DHT11

const char* ssid = "prajwal";    //replace with yours
const char* password = "12345678";   

DHT dht(DHTPIN, DHTTYPE);

AsyncWebServer server(80);

float temperature = 0.0;
float humidity = 0.0;

float temperatureHistory[24];  // Increased the history size to 24
float humidityHistory[24];     // Increased the history size to 24
int historyIndex = 0;

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    String html = "<html><head><title>Weather Station</title>";
    html += "<script src=\"https://cdn.jsdelivr.net/npm/chart.js\"></script>";
    html += "<style>";
    html += "body { font-family: 'Arial', sans-serif; background: linear-gradient(135deg, #67b26f, #4ca2cd); color: #333; margin: 0; padding: 0; }";
    html += "header { background-color: #333; color: white; text-align: center; padding: 30px 20px; border-bottom: 5px solid #ff9f00; border-top: 5px solid #ff9f00 }";
    html += "h1 { font-size: 2.5em; margin: 0; }";
    html += ".container { display: flex; flex-wrap: wrap; justify-content: space-around; padding: 20px; }";
    html += ".section { background: rgba(255, 255, 255, 0.8); padding: 30px; border-radius: 12px; box-shadow: 0 4px 8px rgba(0, 0, 0, 0.2); margin: 20px; width: 45%; max-width: 600px; transition: transform 0.3s ease-in-out; }";
    html += ".section:hover { transform: scale(1.05); }";
    html += ".section h2 { font-size: 1.8em; color: #333; margin-bottom: 15px; }";
    html += ".live-data { background: rgba(255, 255, 255, 0.9); padding: 20px; border-radius: 12px; box-shadow: 0 4px 8px rgba(0, 0, 0, 0.1); width: 45%; max-width: 400px; margin: 20px auto; text-align: center; }";
    html += ".live-data p { font-size: 1.3em; color: #333; font-weight: bold; }";  // Fix for text color
    html += "#tempChart, #humidityChart { width: 100%; height: 400px; border-radius: 10px; background-color: #fff; box-shadow: 0 4px 10px rgba(0, 0, 0, 0.1); margin-top: 20px; }";
    html += "</style>";
    html += "</head><body>";


    html += "<header><h1>Weather Monitoring IOT With Integrated Server</h1><br/></header>";
    
    html += "<div class=\"live-data\">";
    html += "<h2 >Current Weather</h2>";
    html += "<p id=\"tempDisplay\">Temperature: " + String(temperature) + " °C</p>";
    html += "<p id=\"humidityDisplay\">Humidity: " + String(humidity) + " %</p>";
    html += "</div>";

    html += "<div class=\"container\">";
    html += "<div class=\"section\">";
    html += "<h2>Temperature Graph</h2>";
    html += "<canvas id=\"tempChart\"></canvas>";
    html += "</div>";
    html += "<div class=\"section\">";
    html += "<h2>Humidity Graph</h2>";
    html += "<canvas id=\"humidityChart\"></canvas>";
    html += "</div>";
    html += "</div>";

    html += "<header><h3>Mini Project By: V Pallavi | k jahnavi | Vaishnavi | Duraga maitri <br/><br/> Dept of Computer science & design <br/> KS institute of Technology</h3></header>";
    

    html += "<script>";
    html += "var tempCtx = document.getElementById('tempChart').getContext('2d');";
    html += "var humidityCtx = document.getElementById('humidityChart').getContext('2d');";
    html += "var tempData = [];";  // Stores temperature values
    html += "var humidityData = [];";  // Stores humidity values
    html += "var labels = [];";  // Stores time labels

    html += "var tempChart = new Chart(tempCtx, {";
    html += "type: 'line',";
    html += "data: { labels: labels, datasets: [{ label: 'Temperature (°C)', data: tempData, borderColor: 'rgba(255, 99, 132, 1)', fill: false, tension: 0.4 }] },";
    html += "options: { responsive: true, maintainAspectRatio: true, scales: { y: { beginAtZero: false }, x: { title: { display: true, text: 'Time (HH:MM)' } } }, plugins: { legend: { position: 'top' }, tooltip: { mode: 'index', intersect: false } } }";
    html += "});";
    
    html += "var humidityChart = new Chart(humidityCtx, {";
    html += "type: 'line',";
    html += "data: { labels: labels, datasets: [{ label: 'Humidity (%)', data: humidityData, borderColor: 'rgba(54, 162, 235, 1)', fill: false, tension: 0.4 }] },";
    html += "options: { responsive: true, maintainAspectRatio: true, scales: { y: { beginAtZero: false }, x: { title: { display: true, text: 'Time (HH:MM)' } } }, plugins: { legend: { position: 'top' }, tooltip: { mode: 'index', intersect: false } } }";
    html += "});";

    html += "function updateWeatherData() {";
    html += "fetch('/data')";
    html += ".then(response => response.json())";
    html += ".then(data => {";
    html += "  var temp = data.temperature;";
    html += "  var humidity = data.humidity;";
    html += "  var timestamp = new Date().toLocaleTimeString();";
    html += "  labels.push(timestamp);";
    html += "  tempData.push(temp);";
    html += "  humidityData.push(humidity);";
    html += "  if (tempData.length > 24) { tempData.shift(); humidityData.shift(); labels.shift(); }"; // Keeping only the last 24 entries
    html += "  document.getElementById('tempDisplay').innerText = 'Temperature: ' + temp + ' °C';";
    html += "  document.getElementById('humidityDisplay').innerText = 'Humidity: ' + humidity + ' %';";
    html += "  tempChart.update();";
    html += "  humidityChart.update();";
    html += "});";
    html += "}";
    html += "setInterval(updateWeatherData, 3000);";  // Reduced delay to 3 seconds
    html += "</script>";
    html += "</body></html>";

    request->send(200, "text/html", html);
  });

  server.on("/data", HTTP_GET, [](AsyncWebServerRequest *request){
    temperature = dht.readTemperature();
    humidity = dht.readHumidity();

    if (isnan(temperature) || isnan(humidity)) {
      temperature = 0.0;
      humidity = 0.0;
    }

    DynamicJsonDocument doc(1024);
    doc["temperature"] = temperature;
    doc["humidity"] = humidity;

    String response;
    serializeJson(doc, response);
    request->send(200, "application/json", response);
  });

  server.begin();
}

void loop() {
}
