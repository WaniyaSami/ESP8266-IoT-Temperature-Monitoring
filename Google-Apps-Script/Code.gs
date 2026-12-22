function getSensorData() {
  const firebaseURL = "YOUR_FIREBASE_DATABASE_URL";

  const response = UrlFetchApp.fetch(firebaseURL + "/sensor.json");
  const data = JSON.parse(response.getContentText());

  const sheet = SpreadsheetApp
    .getActiveSpreadsheet()
    .getActiveSheet();

  sheet.appendRow([
    new Date(),
    data.temperature,
    data.humidity
  ]);
}
