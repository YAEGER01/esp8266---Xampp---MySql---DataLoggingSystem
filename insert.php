<?php
include 'conn.php';
if ($_SERVER["REQUEST_METHOD"] == "POST") {
 $temperature = $_POST['temperature'];
 $humidity = $_POST['humidity'];
 $stmt = $conn->prepare("INSERT INTO sensor_data (temperature, humidity) VALUES (?,    
?)");
 $stmt->bind_param("dd", $temperature, $humidity);
 if ($stmt->execute()) {
  echo "Data saved successfully";
 } else {
  echo "Insert failed";
 }
 $stmt->close();
}
$conn->close();
?>