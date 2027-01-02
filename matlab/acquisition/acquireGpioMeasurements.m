function measurements = acquireGpioMeasurements(port, baudRate)
    % Acquire GPIO measurements from Arduino UNO R4 WiFi.
    % Inputs:
    %   port     - Serial port name
    %   baudRate - Serial communication speed
    % Output:
    %   measurements - Table with timestamp_us (uint32), pinNumber (uint8) and state (logical).

    arguments
        port (1,1) string {mustBeNonzeroLengthText}
        baudRate (1,1) double {mustBePositive, mustBeInteger, mustBeFinite}
    end

    availablePorts = serialportlist("available");

    if ~ismember(port, availablePorts)
        error("gpio:PortUnavailable", "Selected port %s is unavailable", port);
    end

    device = serialport(port, baudRate);
    device.Timeout = 90;

    configureTerminator(device, "CR/LF");
    fprintf("Port: %s\n", device.Port);
    fprintf("Baud rate: %d\n", device.BaudRate);

    flush(device);
    writeline(device, "READ");

    measurements = readGpioFrame(@() readline(device));
end
