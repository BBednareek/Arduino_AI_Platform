function measurements = readGpioFrame(nextLine)
    % Read one complete GPIO frame. nextLine returns a string without CR/LF.
    % A timeout or invalid line aborts the frame before any table is returned.
    arguments
        nextLine (1,1) function_handle
    end

    count = parseBegin(requiredLine(nextLine, "BEGIN"));
    if requiredLine(nextLine, "CSV header") ~= "timestamp_us,pin,state"
        error("gpio:InvalidHeader", "Expected timestamp_us,pin,state.");
    end

    timestamps = zeros(count, 1, "uint32");
    pinNumber = zeros(count, 1, "uint8");
    ledState = false(count, 1);

    for i = 1:count
        line = requiredLine(nextLine, "record " + i);
        [timestamps(i), pinNumber(i), ledState(i)] = parseRecord(line, i);
    end

    validateEnd(requiredLine(nextLine, "END"), count);
    measurements = table(timestamps, pinNumber, ledState, ...
        VariableNames=["timestamp_us", "pinNumber", "state"]);
end

function line = requiredLine(nextLine, context)
    line = nextLine();
    if isempty(line) || ismissing(line)
        error("gpio:Timeout", "Timeout while reading %s.", context);
    end
end

function count = parseBegin(line)
    parts = split(line, ",");
    if numel(parts) ~= 3 || parts(1) ~= "BEGIN"
        error("gpio:InvalidBegin", "Expected BEGIN,count,overflow.");
    end

    maxRecordCount = 1000;
    count = parseUnsigned(parts(2));
    if isnan(count) || count > maxRecordCount
        error("gpio:InvalidCount", "Invalid record count '%s'.", parts(2));
    end

    if parts(3) == "1"
        error("gpio:Overflow", "Arduino reported a recorder overflow.");
    elseif parts(3) ~= "0"
        error("gpio:InvalidOverflow", "Invalid overflow flag '%s'.", parts(3));
    end
end

function [timestamp, pin, state] = parseRecord(line, index)
    parts = split(line, ",");
    if numel(parts) ~= 3
        error("gpio:InvalidRecord", "Record %d must have three fields.", index);
    end

    timestamp = parseUnsigned(parts(1));
    if isnan(timestamp) || timestamp > double(intmax("uint32"))
        error("gpio:InvalidTimestamp", "Record %d has invalid timestamp '%s'.", index, parts(1));
    end

    pin = parseUnsigned(parts(2));
    if ~ismember(pin, [8, 12, 13])
        error("gpio:InvalidPin", "Record %d has invalid pin '%s'.", index, parts(2));
    end

    if ~ismember(parts(3), ["0", "1"])
        error("gpio:InvalidState", "Record %d has invalid LED state '%s'.", index, parts(3));
    end
    state = parts(3) == "1";
end

function validateEnd(line, count)
    parts = split(line, ",");
    if numel(parts) ~= 2 || parts(1) ~= "END"
        error("gpio:InvalidEnd", "Expected END,count.");
    end

    footerCount = parseUnsigned(parts(2));
    if footerCount ~= count
        error("gpio:CountMismatch", "Expected END,%d but received '%s'.", count, line);
    end
end

function value = parseUnsigned(field)
    % The firmware prints decimal digits only. Reject signs and exponents.
    if matches(field, digitsPattern)
        value = str2double(field);
    else
        value = NaN;
    end
end
