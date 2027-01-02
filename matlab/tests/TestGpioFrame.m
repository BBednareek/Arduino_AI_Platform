classdef TestGpioFrame < matlab.unittest.TestCase
    methods (TestClassSetup)
        function addAcquisitionFolder(testCase)
            matlabRoot = fileparts(fileparts(mfilename("fullpath")));
            testCase.applyFixture(matlab.unittest.fixtures.PathFixture( ...
                fullfile(matlabRoot, "acquisition")));
        end
    end

    methods (Test)
        function readsFullExperiment(testCase)
            % Each tick visits D13, D8 and D12 in that order.
            ticks = 1:1200;
            periods = [2; 5; 10];
            pins = [13; 8; 12];
            [channel, tick] = find(mod(ticks, periods) == 0);
            time = uint32(tick * 50000);
            pin = uint8(pins(channel));
            state = mod(tick ./ periods(channel), 2) == 1;
            rows = compose("%u,%u,%d", time, pin, state);
            result = decode(["BEGIN,960,0"; "timestamp_us,pin,state"; rows; "END,960"]);
            testCase.verifySize(result, [960, 3]);
            testCase.verifyEqual(result.timestamp_us, time);
            testCase.verifyEqual(result.pinNumber, pin);
            testCase.verifyEqual(result.state, state);
        end

        function acceptsTimestampLimits(testCase)
            result = decode(["BEGIN,2,0"; "timestamp_us,pin,state"; ...
                "0,8,1"; "4294967295,8,0"; "END,2"]);
            testCase.verifyEqual(result.timestamp_us, uint32([0; 4294967295]));
        end

        function acceptsEmptyFrame(testCase)
            result = decode(["BEGIN,0,0"; "timestamp_us,pin,state"; "END,0"]);
            testCase.verifySize(result, [0, 3]);
        end

        function rejectsBadBegin(testCase)
            for count = ["-1", "1.5", "1001", "NaN", "1e2", ""]
                testCase.verifyError(@() decode("BEGIN," + count + ",0"), "gpio:InvalidCount");
            end
            testCase.verifyError(@() decode("BEGIN,1"), "gpio:InvalidBegin");
            testCase.verifyError(@() decode("BEGIN,1,1"), "gpio:Overflow");
            testCase.verifyError(@() decode("BEGIN,1,2"), "gpio:InvalidOverflow");
        end

        function rejectsBadHeader(testCase)
            for header = ["timestamp_us,pin", "timestamp_us,pin,state,x", "pin,timestamp_us,state"]
                testCase.verifyError(@() decode(["BEGIN,1,0"; header]), "gpio:InvalidHeader");
            end
        end

        function rejectsBadRecord(testCase)
            prefix = ["BEGIN,1,0"; "timestamp_us,pin,state"];
            for time = ["-1", "1.5", "4294967296", "NaN", ""]
                testCase.verifyError(@() decode([prefix; time + ",8,1"]), "gpio:InvalidTimestamp");
            end
            testCase.verifyError(@() decode([prefix; "0,8"]), "gpio:InvalidRecord");
            testCase.verifyError(@() decode([prefix; "0,9,1"]), "gpio:InvalidPin");
            testCase.verifyError(@() decode([prefix; "0,8,2"]), "gpio:InvalidState");
        end

        function rejectsBadEnd(testCase)
            prefix = ["BEGIN,1,0"; "timestamp_us,pin,state"; "100,13,1"];
            for footer = ["END,2", "END,x"]
                testCase.verifyError(@() decode([prefix; footer]), "gpio:CountMismatch");
            end
            for footer = ["BAD,1", "END,1,x"]
                testCase.verifyError(@() decode([prefix; footer]), "gpio:InvalidEnd");
            end
        end

        function reportsTimeoutAtEveryStage(testCase)
            frame = ["BEGIN,2,0"; "timestamp_us,pin,state"; "1,8,1"; "2,8,0"; "END,2"];
            for n = 0:numel(frame)-1
                testCase.verifyError(@() decode(frame(1:n)), "gpio:Timeout");
            end
        end
    end
end

function result = decode(lines)
    % The nested function retains its position between calls, like a port.
    position = 0;
    result = readGpioFrame(@nextLine);

    function line = nextLine()
        position = position + 1;
        if position > numel(lines)
            line = [];
        else
            line = lines(position);
        end
    end
end
