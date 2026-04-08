<?php
include 'conn.php';
$sql = "SELECT * FROM sensor_data ORDER BY id DESC";
$result = $conn->query($sql);
if ($result->num_rows > 0) {
 while ($row = $result->fetch_assoc()) {
  echo "ID: " . $row["id"] .
   " | Temperature: " . $row["temperature"] .
   " | Humidity: " . $row["humidity"] .
   " | Date: " . $row["created_at"] . "<br>";
 }
} else {
 echo "No records found";
}
$conn->close();
?>