const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <link rel="stylesheet" type="text/css" href="/style.css">
  <script>
    function fetchDistance() {
      fetch('/distance').then(response => response.text()).then(data => {
        document.getElementById('distance').innerHTML = data + ' cm';
        setTimeout(fetchDistance, 1000);
      });
    }
    window.onload = fetchDistance;
  </script>
</head>
<body>
  <h1>ESP32 Web Server</h1>
  <p>Distance: <span id="distance">Loading...</span></p>
</body>
</html>
)rawliteral";